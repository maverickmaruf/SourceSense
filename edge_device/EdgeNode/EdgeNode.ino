#include <Arduino.h>
#include <DHT.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_system.h>
#include <sys/time.h>
#include <time.h>
#include "model.h"

// =======================================
// WIFI & CLOUD CONFIGURATION
// =======================================
// Wi-Fi name/password, server URL and this node's device key live in
// secrets.h next to this sketch. It is git-ignored: copy secrets.example.h
// to secrets.h and fill it in. Never commit real values.
#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "secrets.h missing: copy secrets.example.h to secrets.h in this sketch folder and fill it in."
#endif

const char *ssid = WIFI_SSID;
const char *password = WIFI_PASSWORD;
const char *serverUrl = SERVER_URL;
const char *deviceKey = DEVICE_KEY;   // sent as X-Device-Key; must match DEVICE_KEYS on the server
const int node_id = NODE_ID;

// =======================================
// HARDWARE PINOUT (SINGLE ESP32)
// =======================================
#define MQ2_PIN   34   // Smoke, LPG, Methane, Combustibles (ADC1)
#define MQ7_PIN   35   // Carbon Monoxide - CO (ADC1)
#define MQ135_PIN 32   // NH3, Benzene, VOCs, Air Quality (ADC1)

#define DHT_PIN   4
#define DHT_TYPE  DHT22

#define PMS_RX_PIN 16  // ESP32 RX2 <- PMS7003 TX
#define PMS_TX_PIN 17  // ESP32 TX2 -> PMS7003 RX

// No actuator is wired to this node. It is a sensing-only device: every
// mitigation action is decided and dispatched by the SourceSense cloud.

// =======================================
// SENSORS & TINYML INSTANCES
// =======================================
DHT dht(DHT_PIN, DHT_TYPE);
HardwareSerial PMSSerial(2);
Eloquent::ML::Port::RandomForest classifier;

// =======================================
// PMS7003 STATE
// =======================================
uint8_t pmsBuffer[32];
uint8_t pmsIndex = 0;

uint16_t pm1_0 = 0;
uint16_t pm2_5 = 0;
uint16_t pm10  = 0;

bool pmsDataAvailable = false;
unsigned long lastPMSUpdate = 0;

// =======================================
// TIMING & FILTERING
// =======================================
bool isCloudConnected = false;
unsigned long lastInferenceLoop = 0;

// =======================================
// UPLOAD POLICY (the only line that differs between the two firmware variants)
//   0 = CONTINUOUS      : upload every sample (5 s). Used for live demos and analysis.
//   1 = BANDWIDTH_SAVER : upload every sample only while local AQI is bad,
//                         otherwise send one heartbeat every 2 minutes.
// =======================================
#define BANDWIDTH_SAVER 0

const unsigned long SAMPLE_INTERVAL    = 5000;    // sensors + TinyML every 5 s (both variants)
const unsigned long HEARTBEAT_INTERVAL = 120000;  // bandwidth saver: report every 2 min when air is OK
const int AQI_ALERT_THRESHOLD          = 100;     // bandwidth saver: local AQI above this = "bad", upload immediately
const int CLEAR_SAMPLES_REQUIRED       = 3;       // bandwidth saver: consecutive OK samples before leaving alert mode

unsigned long lastUploadMs = 0;
bool hasUploaded = false;
bool aqiAlertMode = false;
int clearSampleCount = 0;

// Exponential Moving Average (EMA) smoothing on 10-bit normalized MQ values
const float EMA_ALPHA = 0.25f;
float emaMq2   = -1.0f;
float emaMq7   = -1.0f;
float emaMq135 = -1.0f;

// One queued sample (store-and-forward queue below). Declared before the first
// function: the Arduino builder puts function prototypes above that point, and
// prototypes such as enqueueSample(const Sample &) need the type already known.
struct Sample {
  unsigned long ms;  // millis() when measured
  time_t epoch;      // UTC seconds when measured, 0 if the clock was not set yet
  float temp, hum, pm1, pm25, pm10, mq2, mq7, mq135;  // NAN = no valid reading
};

// =======================================
// ADC HELPERS (12-bit ESP32 -> 10-bit ML scale)
// =======================================
int readAverageADC(int pin, int samples = 20) {
  long total = 0;
  for (int i = 0; i < samples; i++) {
    total += analogRead(pin);
    delay(5);
  }
  return (int)(total / samples);
}

float normalizeTo10Bit(int raw12Bit) {
  // ESP32 ADC is 12-bit (0-4095); backend & model.h use 10-bit scale (0-1023)
  return (float)raw12Bit / 4.0f;
}

// MQ-7 low-range read. In clean air the MQ-7 module's output (1 kOhm load
// resistor on most boards) sits around 0.05-0.15 V, and the ESP32 ADC at
// 11 dB reads 0 for anything under roughly 0.1-0.15 V. That is why MQ-7
// showed 0 most of the time but rose when lighter gas reached it.
// Fix in firmware: read at 0 dB attenuation (full scale about 0.95 V, much
// finer at the bottom) with the eFuse-calibrated analogReadMilliVolts(), and
// only fall back to 11 dB when the signal is near the 0 dB ceiling.
// Returned on the same 10-bit-of-3.3 V scale as the other channels.
// Hardware fix that helps more: a 10 kOhm load resistor on the MQ-7 module
// (in place of the 1 kOhm "102" SMD resistor) raises the clean-air output
// about tenfold, well inside the ADC range.
float readMq7LowRange(int samples = 32) {
  analogSetPinAttenuation(MQ7_PIN, ADC_0db);
  delay(2);
  uint32_t total = 0;
  for (int i = 0; i < samples; i++) { total += analogReadMilliVolts(MQ7_PIN); delay(2); }
  float mv = (float)total / samples;
  if (mv > 850.0f) {                       // near the 0 dB ceiling: use the full range
    analogSetPinAttenuation(MQ7_PIN, ADC_11db);
    delay(2);
    total = 0;
    for (int i = 0; i < samples; i++) { total += analogReadMilliVolts(MQ7_PIN); delay(2); }
    mv = (float)total / samples;
  }
  analogSetPinAttenuation(MQ7_PIN, ADC_11db);
  return mv * 1023.0f / 3300.0f;
}

float applyEMA(float currentVal, float &emaState) {
  if (emaState < 0.0f) {
    emaState = currentVal;
  } else {
    emaState = (EMA_ALPHA * currentVal) + ((1.0f - EMA_ALPHA) * emaState);
  }
  return emaState;
}

// =======================================
// PMS7003 DATA PARSER
// =======================================
void readPMS7003() {
  while (PMSSerial.available()) {
    uint8_t incomingByte = PMSSerial.read();

    if (pmsIndex == 0) {
      if (incomingByte == 0x42) {
        pmsBuffer[pmsIndex++] = incomingByte;
      }
      continue;
    }

    if (pmsIndex == 1) {
      if (incomingByte == 0x4D) {
        pmsBuffer[pmsIndex++] = incomingByte;
      } else {
        pmsIndex = 0;
        if (incomingByte == 0x42) {
          pmsBuffer[pmsIndex++] = incomingByte;
        }
      }
      continue;
    }

    pmsBuffer[pmsIndex++] = incomingByte;

    if (pmsIndex == 32) {
      pmsIndex = 0;

      if (pmsBuffer[2] != 0x00 || pmsBuffer[3] != 0x1C) {
        continue;
      }

      uint16_t calculatedChecksum = 0;
      for (int i = 0; i < 30; i++) {
        calculatedChecksum += pmsBuffer[i];
      }

      uint16_t receivedChecksum = ((uint16_t)pmsBuffer[30] << 8) | pmsBuffer[31];
      if (calculatedChecksum != receivedChecksum) {
        continue;
      }

      // Standard particle concentration (ug/m3)
      pm1_0 = ((uint16_t)pmsBuffer[10] << 8) | pmsBuffer[11];
      pm2_5 = ((uint16_t)pmsBuffer[12] << 8) | pmsBuffer[13];
      pm10  = ((uint16_t)pmsBuffer[14] << 8) | pmsBuffer[15];

      pmsDataAvailable = true;
      lastPMSUpdate = millis();
    }
  }
}

// =======================================
// LOCAL AQI COMPUTATION (EPA / CPCB)
// =======================================
int calculateAQI(float pm25Val, float pm10Val) {
  int aqi25 = 0;
  if (pm25Val <= 12.0f)
    aqi25 = (int)((50.0f / 12.0f) * pm25Val);
  else if (pm25Val <= 35.4f)
    aqi25 = (int)((49.0f / 23.3f) * (pm25Val - 12.1f) + 51.0f);
  else if (pm25Val <= 55.4f)
    aqi25 = (int)((49.0f / 19.9f) * (pm25Val - 35.5f) + 101.0f);
  else if (pm25Val <= 150.4f)
    aqi25 = (int)((49.0f / 94.9f) * (pm25Val - 55.5f) + 151.0f);
  else
    aqi25 = 201;

  int aqi10 = 0;
  if (pm10Val <= 54.0f)
    aqi10 = (int)((50.0f / 54.0f) * pm10Val);
  else if (pm10Val <= 154.0f)
    aqi10 = (int)((49.0f / 99.0f) * (pm10Val - 55.0f) + 51.0f);
  else if (pm10Val <= 254.0f)
    aqi10 = (int)((49.0f / 99.0f) * (pm10Val - 155.0f) + 101.0f);
  else
    aqi10 = 151;

  return (aqi25 > aqi10) ? aqi25 : aqi10;
}

// =======================================
// STORE-AND-FORWARD QUEUE
// =======================================
// Every sample meant for the cloud is queued first and only removed once the
// server answers 2xx. A Wi-Fi drop or a slow cold start therefore delays
// packets instead of losing them. The server keeps one copy of an exact
// repeat, so resending a packet that was in fact stored is harmless.

// JSON number, or null when the sensor gave no valid value (NAN).
// The cloud stores null as "no data" instead of a made-up number.
String jsonNum(float v, int decimals) {
  return isnan(v) ? String("null") : String(v, decimals);
}

const int QUEUE_SIZE = 360;          // 30 min of 5 s samples (~17 KB RAM); oldest dropped when full
const int MAX_SENDS_PER_LOOP = 6;    // catch up a backlog without starving sampling
const int SEND_NOT_READY = -100;     // no valid clock yet, keep the packet
Sample sampleQueue[QUEUE_SIZE];
int queueHead = 0;                   // index of the oldest sample
int queueCount = 0;
unsigned long droppedSamples = 0;

bool clockIsSet() { return time(nullptr) > 1577836800; }  // after 2020-01-01

void enqueueSample(const Sample &s) {
  if (queueCount == QUEUE_SIZE) {  // full: drop the oldest so the newest is kept
    queueHead = (queueHead + 1) % QUEUE_SIZE;
    queueCount--;
    droppedSamples++;
  }
  sampleQueue[(queueHead + queueCount) % QUEUE_SIZE] = s;
  queueCount++;
}

// POST one sample. Returns the HTTP status, a negative HTTPClient error, or
// SEND_NOT_READY when the sample has no real time yet.
int postSample(const Sample &s) {
  time_t epoch = s.epoch;
  if (epoch == 0) {
    // Measured before NTP sync: back-date it from the time that has passed since.
    if (!clockIsSet()) return SEND_NOT_READY;
    epoch = time(nullptr) - (time_t)((millis() - s.ms) / 1000UL);
  }
  struct tm timeinfo;
  gmtime_r(&epoch, &timeinfo);
  char timeStringBuff[32];
  strftime(timeStringBuff, sizeof(timeStringBuff), "%Y-%m-%dT%H:%M:%SZ", &timeinfo);

  // https for the cloud, plain http for a laptop on the same Wi-Fi (local demo).
  // setInsecure() skips certificate checks: the device key still authenticates
  // the node, but pin the server certificate before a real deployment.
  WiFiClientSecure secureClient;
  WiFiClient plainClient;
  const bool useTls = strncmp(serverUrl, "https://", 8) == 0;

  HTTPClient http;
  http.setTimeout(20000);
  if (useTls) {
    secureClient.setInsecure();
    http.begin(secureClient, serverUrl);
  } else {
    http.begin(plainClient, serverUrl);
  }
  http.addHeader("Content-Type", "application/json");
  if (deviceKey[0] != '\0') {
    http.addHeader("X-Device-Key", deviceKey);
  }

  // 3-MQ ESP32 schema payload
  String payload = "{";
  payload += "\"node_id\":" + String(node_id) + ",";
  payload += "\"Timestamp\":\"" + String(timeStringBuff) + "\",";
  payload += "\"Temperature_C\":" + jsonNum(s.temp, 2) + ",";
  payload += "\"Humidity_Percent\":" + jsonNum(s.hum, 2) + ",";
  payload += "\"PM1.0\":" + jsonNum(s.pm1, 1) + ",";
  payload += "\"PM2.5\":" + jsonNum(s.pm25, 1) + ",";
  payload += "\"PM10\":" + jsonNum(s.pm10, 1) + ",";
  payload += "\"MQ2\":" + String(s.mq2, 2) + ",";
  payload += "\"MQ7\":" + String(s.mq7, 2) + ",";
  payload += "\"MQ135\":" + String(s.mq135, 2) + ",";
  // Lets the cloud judge live/offline by the right interval (5 s or 2 min heartbeat)
  payload += "\"upload_mode\":\"" + String(BANDWIDTH_SAVER ? "bandwidth_saver" : "continuous") + "\"";
  // No battery_level / is_solar_charging: this board has no battery monitor,
  // so it reports nothing rather than a fixed number.
  payload += "}";

  int code = http.POST(payload);
  if (code > 0) {
    String response = http.getString();
    Serial.printf("[Node ID: %d] POST %s -> %d %s\n", node_id, timeStringBuff, code,
                  code >= 300 ? response.c_str() : "");
  } else {
    Serial.printf("[Node ID: %d] POST %s failed: %s\n", node_id, timeStringBuff,
                  http.errorToString(code).c_str());
  }
  http.end();
  return code;
}

// Fallback clock. Some networks (campus or venue Wi-Fi) block NTP (UDP 123),
// and without a real clock no sample can be sent. Every HTTP answer carries a
// "Date" header, so read the time from our own server's /health instead.
unsigned long lastHttpClockAttempt = 0;
bool syncClockFromServer() {
  String url = String(serverUrl);
  int api = url.indexOf("/api/");
  String healthUrl = (api > 0 ? url.substring(0, api) : url) + "/health";

  WiFiClientSecure secureClient;
  WiFiClient plainClient;
  HTTPClient http;
  http.setTimeout(20000);
  if (healthUrl.startsWith("https://")) {
    secureClient.setInsecure();
    http.begin(secureClient, healthUrl);
  } else {
    http.begin(plainClient, healthUrl);
  }
  const char *wanted[] = {"Date"};
  http.collectHeaders(wanted, 1);
  int code = http.GET();
  String date = http.header("Date");   // e.g. "Sun, 06 Dec 2026 17:45:12 GMT"
  http.end();
  if (code <= 0 || date.length() < 29) {
    Serial.printf("[Clock] No time from server (%d)\n", code);
    return false;
  }
  int d, y, H, M, S;
  char mon[4] = {0};
  if (sscanf(date.c_str() + 5, "%d %3s %d %d:%d:%d", &d, mon, &y, &H, &M, &S) != 6) return false;
  const char *months = "JanFebMarAprMayJunJulAugSepOctNovDec";
  const char *m = strstr(months, mon);
  if (m == nullptr) return false;
  struct tm t = {};
  t.tm_mday = d; t.tm_mon = (m - months) / 3; t.tm_year = y - 1900;
  t.tm_hour = H; t.tm_min = M; t.tm_sec = S;
  time_t epoch = mktime(&t);            // TZ is UTC (configTime(0, 0, ...)), so this is UTC
  struct timeval tv = { epoch, 0 };
  settimeofday(&tv, nullptr);
  Serial.printf("[Clock] Set from server Date header: %s\n", date.c_str());
  return clockIsSet();
}

// Send queued samples oldest first, stopping at the first failure so order is kept.
void flushQueue() {
  int sent = 0;
  while (queueCount > 0 && sent < MAX_SENDS_PER_LOOP && WiFi.status() == WL_CONNECTED) {
    int code = postSample(sampleQueue[queueHead]);
    if (code == SEND_NOT_READY) {
      // No NTP answer yet. After 20 s, ask our server for the time (every 30 s).
      unsigned long nowMs = millis();
      if (nowMs > 20000 && (lastHttpClockAttempt == 0 || nowMs - lastHttpClockAttempt >= 30000)) {
        lastHttpClockAttempt = nowMs;
        if (syncClockFromServer()) continue;
      }
      Serial.println("[Queue] Waiting for a real clock (NTP or server time) before sending");
      return;
    }
    const bool stored = code >= 200 && code < 300;
    // A 4xx other than auth/timeout/rate-limit will never succeed: drop it so it
    // cannot block the packets behind it.
    const bool rejected = code >= 400 && code < 500 && code != 401 && code != 408 && code != 429;
    if (!stored && !rejected) {
      Serial.printf("[Queue] %d packet(s) kept for retry\n", queueCount);
      return;
    }
    if (rejected) Serial.printf("[Queue] Server rejected a packet (HTTP %d), dropping it\n", code);
    queueHead = (queueHead + 1) % QUEUE_SIZE;
    queueCount--;
    sent++;
  }
}

// Wi-Fi can drop for minutes at a venue; keep trying in the background.
unsigned long lastWifiAttempt = 0;
void keepWifiAlive(unsigned long nowMs) {
  if (WiFi.status() == WL_CONNECTED) return;
  if (nowMs - lastWifiAttempt < 15000) return;
  lastWifiAttempt = nowMs;
  Serial.println("[WiFi] Disconnected, reconnecting...");
  WiFi.disconnect();
  WiFi.begin(ssid, password);
}

// Why the board last restarted. "brownout" means the supply voltage dipped:
// almost always the Wi-Fi radio starting while the MQ heaters and PMS7003
// pull current from the same weak 5 V line.
const char *resetReasonText(esp_reset_reason_t r) {
  switch (r) {
    case ESP_RST_POWERON:  return "power on";
    case ESP_RST_BROWNOUT: return "BROWNOUT (supply voltage dipped: check the 5 V supply)";
    case ESP_RST_PANIC:    return "crash (panic)";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "watchdog";
    case ESP_RST_SW:       return "software restart";
    case ESP_RST_EXT:      return "reset pin";
    case ESP_RST_DEEPSLEEP:return "wake from deep sleep";
    default:               return "other";
  }
}

// Power-up order: let the MQ heaters and PMS7003 fan take their start-up
// current first, then start Wi-Fi (the radio's own peaks are 300-500 mA).
const unsigned long POWER_SETTLE_MS = 4000;

// =======================================
// SETUP
// =======================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  // ESP32 12-bit ADC configuration
  analogReadResolution(12);
  analogSetPinAttenuation(MQ2_PIN, ADC_11db);
  analogSetPinAttenuation(MQ7_PIN, ADC_11db);
  analogSetPinAttenuation(MQ135_PIN, ADC_11db);

  dht.begin();
  PMSSerial.begin(9600, SERIAL_8N1, PMS_RX_PIN, PMS_TX_PIN);

  Serial.println();
  Serial.println("========================================");
  Serial.println("   SOURCESENSE ESP32 EDGE NODE v4.1");
  Serial.println("   Sensors: MQ-2 + MQ-7 + MQ-135");
  Serial.println("            PMS7003 + DHT22");
  Serial.println("========================================");

  const esp_reset_reason_t resetReason = esp_reset_reason();
  Serial.printf("Last restart: %s\n", resetReasonText(resetReason));

  // Stagger the start-up load so the supply is not hit by heaters and radio at once.
  Serial.printf("Letting sensor heaters settle for %lu s before Wi-Fi...\n", POWER_SETTLE_MS / 1000UL);
  delay(resetReason == ESP_RST_BROWNOUT ? 2 * POWER_SETTLE_MS : POWER_SETTLE_MS);

  Serial.print("Connecting to WiFi");
  WiFi.mode(WIFI_STA);
  // Lower transmit power = smaller current peaks; ample for a router in the same room/hall.
  WiFi.setTxPower(WIFI_POWER_11dBm);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
  // Start SNTP now; it syncs by itself whenever the network comes up.
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 20) {
    delay(500);
    Serial.print(".");
    retries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    isCloudConnected = true;
    Serial.println("\nConnected to WiFi!");
    Serial.print("Syncing NTP time");
    time_t now = time(nullptr);
    int ntpTries = 0;
    while (now < 8 * 3600 * 2 && ntpTries < 20) {
      delay(500);
      Serial.print(".");
      now = time(nullptr);
      ntpTries++;
    }
    Serial.println();
  } else {
    Serial.println("\nWiFi unavailable. Samples are queued; uploads resume when WiFi returns.");
  }

  Serial.printf("SourceSense Edge Node ID %d initialized (ESP32, 7-feature TinyML, upload mode: %s).\n",
                node_id, BANDWIDTH_SAVER ? "BANDWIDTH_SAVER" : "CONTINUOUS");
}

// =======================================
// MAIN LOOP
// =======================================
void loop() {
  // Continuously drain PMS7003 UART buffer so frames are never lost
  readPMS7003();

  unsigned long nowMs = millis();
  if (nowMs - lastInferenceLoop < SAMPLE_INTERVAL) {
    return;
  }
  lastInferenceLoop = nowMs;

  // 1. Read & smooth MQ trio (scaled 12-bit -> 10-bit to align with ML model)
  int rawMq2   = readAverageADC(MQ2_PIN);
  int rawMq7   = readAverageADC(MQ7_PIN);
  int rawMq135 = readAverageADC(MQ135_PIN);

  float mq2Val   = applyEMA(normalizeTo10Bit(rawMq2), emaMq2);
  float mq7Val   = applyEMA(readMq7LowRange(), emaMq7);   // low-range read, see readMq7LowRange()
  float mq135Val = applyEMA(normalizeTo10Bit(rawMq135), emaMq135);

  // 2. Read DHT22 (NAN on a failed read; sent to the cloud as null)
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  // 3. Check PMS7003 freshness (stale frame = no PM data, sent as null)
  bool pmsValid = pmsDataAvailable && (nowMs - lastPMSUpdate < 10000);
  float pm1Val  = pmsValid ? (float)pm1_0 : NAN;
  float pm25Val = pmsValid ? (float)pm2_5 : NAN;
  float pm10Val = pmsValid ? (float)pm10  : NAN;

  // 4-5. Local inference only when its inputs are real
  // Feature vector: [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]
  String classification = "no_data";
  int localAqi = -1;
  if (pmsValid) {
    localAqi = calculateAQI(pm25Val, pm10Val);
    if (pm25Val <= 30.0f && pm10Val <= 50.0f) {
      // CPCB "Good" (AQI 50 or below): clean by rule, as in the cloud.
      // "clean" is not a model class; the model only chooses between sources.
      classification = "clean";
    } else if (!isnan(hum)) {
      float ratio = (pm25Val > 0.0f) ? (pm10Val / pm25Val) : -1.0f;
      float features[7] = {ratio, pm25Val, pm10Val, mq2Val, mq7Val, mq135Val, hum};
      classification = String(classifier.predictLabel(features));
    }
  }
  if (!pmsValid) Serial.printf("[Node ID: %d] PMS7003: no fresh frame, PM sent as null\n", node_id);
  if (isnan(temp) || isnan(hum)) Serial.printf("[Node ID: %d] DHT22: read failed, temperature/humidity sent as null\n", node_id);

  Serial.printf("[Node ID: %d] PM2.5=%.1f PM10=%.1f | MQ2=%.1f(raw %d) MQ7=%.1f(raw %d) MQ135=%.1f(raw %d) | RH=%.1f%% T=%.1fC | AQI=%d | Class=%s\n",
                node_id, pm25Val, pm10Val,
                mq2Val, rawMq2, mq7Val, rawMq7, mq135Val, rawMq135,
                hum, temp, localAqi, classification.c_str());

  // 6. Upload decision (no local actuation: mitigation is cloud-side)
  bool shouldUpload = true;
  const char *uploadReason = "continuous";
#if BANDWIDTH_SAVER
  bool leavingAlert = false;
  if (pmsValid && localAqi > AQI_ALERT_THRESHOLD) {
    aqiAlertMode = true;
    clearSampleCount = 0;
  } else if (aqiAlertMode && ++clearSampleCount >= CLEAR_SAMPLES_REQUIRED) {
    aqiAlertMode = false;
    leavingAlert = true;  // send this sample so the cloud sees the recovery
  }

  if (aqiAlertMode) {
    uploadReason = "aqi_alert";
  } else if (leavingAlert) {
    uploadReason = "aqi_recovered";
  } else if (!hasUploaded || nowMs - lastUploadMs >= HEARTBEAT_INTERVAL) {
    uploadReason = "heartbeat";
  } else {
    shouldUpload = false;
  }
#endif

  // 7. Cloud telemetry: queue the sample, then send what the link allows
  if (shouldUpload) {
    Sample sample = { nowMs, clockIsSet() ? time(nullptr) : (time_t)0,
                      temp, hum, pm1Val, pm25Val, pm10Val, mq2Val, mq7Val, mq135Val };
    enqueueSample(sample);
    lastUploadMs = nowMs;
    hasUploaded = true;
    Serial.printf("[Node ID: %d] Queued (%s). Waiting: %d, dropped when full: %lu\n",
                  node_id, uploadReason, queueCount, droppedSamples);
  } else {
    Serial.printf("[Node ID: %d] Bandwidth saver: AQI %d <= %d, next heartbeat in %lus\n",
                  node_id, localAqi, AQI_ALERT_THRESHOLD,
                  (HEARTBEAT_INTERVAL - (nowMs - lastUploadMs)) / 1000UL);
  }

  keepWifiAlive(nowMs);
  isCloudConnected = (WiFi.status() == WL_CONNECTED);
  flushQueue();
}
