#include <Arduino.h>
#include <DHT.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <time.h>
#include "model.h"

// =======================================
// WIFI & CLOUD CONFIGURATION
// =======================================
const char *ssid = "Head_Quarter";
const char *password = "35622659";
const char *serverUrl = "https://sourcesense-4.onrender.com/api/v1/readings";
const int node_id = 30;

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

#define RELAY_PIN  26  // Misting / Suppression Relay Output (Active HIGH)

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
unsigned long lastCloudSend = 0;

const unsigned long INFERENCE_INTERVAL = 5000;   // 5 sec local edge inference loop
const unsigned long CLOUD_INTERVAL     = 120000; // 2 min normal telemetry interval

// Exponential Moving Average (EMA) smoothing on 10-bit normalized MQ values
const float EMA_ALPHA = 0.25f;
float emaMq2   = -1.0f;
float emaMq7   = -1.0f;
float emaMq135 = -1.0f;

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
// CLOUD TELEMETRY POST
// =======================================
void sendToCloud(float temp, float hum, float pm1Val, float pm25Val, float pm10Val,
                 float mq2Val, float mq7Val, float mq135Val, const String &classification) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.setTimeout(20000);
  http.begin(client, serverUrl);
  http.addHeader("Content-Type", "application/json");

  time_t now = time(nullptr);
  struct tm timeinfo;
  gmtime_r(&now, &timeinfo);

  char timeStringBuff[50];
  if (timeinfo.tm_year < (2020 - 1900)) {
    strcpy(timeStringBuff, "2026-10-02T12:00:00Z");
  } else {
    strftime(timeStringBuff, sizeof(timeStringBuff), "%Y-%m-%dT%H:%M:%SZ", &timeinfo);
  }

  // Send 3-MQ ESP32 schema payload
  String payload = "{";
  payload += "\"node_id\":" + String(node_id) + ",";
  payload += "\"Timestamp\":\"" + String(timeStringBuff) + "\",";
  payload += "\"Temperature_C\":" + String(temp, 2) + ",";
  payload += "\"Humidity_Percent\":" + String(hum, 2) + ",";
  payload += "\"PM1.0\":" + String(pm1Val, 1) + ",";
  payload += "\"PM2.5\":" + String(pm25Val, 1) + ",";
  payload += "\"PM10\":" + String(pm10Val, 1) + ",";
  payload += "\"MQ2\":" + String(mq2Val, 2) + ",";
  payload += "\"MQ7\":" + String(mq7Val, 2) + ",";
  payload += "\"MQ135\":" + String(mq135Val, 2) + ",";
  payload += "\"battery_level\":95.0,";
  payload += "\"is_solar_charging\":true";
  payload += "}";

  int httpResponseCode = http.POST(payload);
  Serial.printf("[Node ID: %d] HTTP POST (%s) -> code: %d\n",
                node_id, classification.c_str(), httpResponseCode);

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.printf("[Node ID: %d] Cloud Response: %s\n", node_id, response.c_str());
  } else {
    Serial.printf("[Node ID: %d] Cloud POST Error: %d\n", node_id, httpResponseCode);
  }

  http.end();
}

// =======================================
// SETUP
// =======================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // ESP32 12-bit ADC configuration
  analogReadResolution(12);
  analogSetPinAttenuation(MQ2_PIN, ADC_11db);
  analogSetPinAttenuation(MQ7_PIN, ADC_11db);
  analogSetPinAttenuation(MQ135_PIN, ADC_11db);

  dht.begin();
  PMSSerial.begin(9600, SERIAL_8N1, PMS_RX_PIN, PMS_TX_PIN);

  Serial.println();
  Serial.println("========================================");
  Serial.println("   SOURCESENSE ESP32 EDGE NODE v4.0");
  Serial.println("   Sensors: MQ-2 + MQ-7 + MQ-135");
  Serial.println("            PMS7003 + DHT22");
  Serial.println("========================================");

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 20) {
    delay(500);
    Serial.print(".");
    retries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    isCloudConnected = true;
    Serial.println("\nConnected to WiFi!");
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");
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
    Serial.println("\nWiFi unavailable. Running in offline edge fail-safe mode.");
  }

  Serial.printf("SourceSense Edge Node ID %d initialized (ESP32, 7-feature TinyML).\n", node_id);
}

// =======================================
// MAIN LOOP
// =======================================
void loop() {
  // Continuously drain PMS7003 UART buffer so frames are never lost
  readPMS7003();

  unsigned long nowMs = millis();
  if (nowMs - lastInferenceLoop < INFERENCE_INTERVAL) {
    return;
  }
  lastInferenceLoop = nowMs;

  // 1. Read & smooth MQ trio (scaled 12-bit -> 10-bit to align with ML model)
  int rawMq2   = readAverageADC(MQ2_PIN);
  int rawMq7   = readAverageADC(MQ7_PIN);
  int rawMq135 = readAverageADC(MQ135_PIN);

  float mq2Val   = applyEMA(normalizeTo10Bit(rawMq2), emaMq2);
  float mq7Val   = applyEMA(normalizeTo10Bit(rawMq7), emaMq7);
  float mq135Val = applyEMA(normalizeTo10Bit(rawMq135), emaMq135);

  // 2. Read DHT22
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();
  if (isnan(temp)) temp = 25.0f;
  if (isnan(hum))  hum  = 60.0f;

  // 3. Check PMS7003 freshness
  bool pmsValid = pmsDataAvailable && (nowMs - lastPMSUpdate < 10000);
  float pm1Val  = pmsValid ? (float)pm1_0 : 0.0f;
  float pm25Val = pmsValid ? (float)pm2_5 : 0.0f;
  float pm10Val = pmsValid ? (float)pm10  : 0.0f;

  // 4. Build 7-Feature Vector: [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]
  float ratio = (pm25Val > 0.0f) ? (pm10Val / pm25Val) : -1.0f;
  float features[7] = {ratio, pm25Val, pm10Val, mq2Val, mq7Val, mq135Val, hum};

  // 5. Autonomous Edge Inference
  String classification = String(classifier.predictLabel(features));
  int localAqi = calculateAQI(pm25Val, pm10Val);

  Serial.printf("[Node ID: %d] PM2.5=%.1f PM10=%.1f | MQ2=%.1f(raw %d) MQ7=%.1f(raw %d) MQ135=%.1f(raw %d) | RH=%.1f%% T=%.1fC | AQI=%d | Class=%s\n",
                node_id, pm25Val, pm10Val,
                mq2Val, rawMq2, mq7Val, rawMq7, mq135Val, rawMq135,
                hum, temp, localAqi, classification.c_str());

  // 6. Fail-Safe Local Actuation Logic
  if (classification == "vehicle_combustion" ||
      classification == "waste_burning" ||
      classification == "construction_dust" ||
      classification == "industrial_emissions") {
    if (pm25Val > 50.0f || pm10Val > 80.0f) {
      Serial.printf("[Node ID: %d] CRITICAL EVENT: Triggering Misting Relay Locally!\n", node_id);
      digitalWrite(RELAY_PIN, HIGH);
    } else {
      digitalWrite(RELAY_PIN, LOW);
    }
  } else {
    digitalWrite(RELAY_PIN, LOW);
  }

  // 7. Dynamic Cloud Telemetry
  unsigned long currentInterval = (localAqi > 50) ? 0 : CLOUD_INTERVAL;
  if (nowMs - lastCloudSend >= currentInterval) {
    if (WiFi.status() == WL_CONNECTED) {
      isCloudConnected = true;
      sendToCloud(temp, hum, pm1Val, pm25Val, pm10Val, mq2Val, mq7Val, mq135Val, classification);
    } else {
      isCloudConnected = false;
      Serial.printf("[Node ID: %d] Cloud offline. Relying on Edge-Native Fail-Safe.\n", node_id);
    }
    lastCloudSend = nowMs;
  }
}
