// SourceSense - Wi-Fi power test (no sensors, no pins touched)
//
// Tells a code problem from a power problem. Flash this on the SAME board, on
// the SAME circuit, with the sensors wired and powered exactly as for EdgeNode.
//
//   - Reboots at "Connecting to WiFi" here too  -> hardware / power (this
//     sketch only uses Wi-Fi; it reads no sensor and drives no pin).
//   - Connects and keeps printing "OK"           -> the board and supply are
//     fine; send the log and we look at the EdgeNode code again.
//
// Wi-Fi name and password: copy secrets.h from edge_device/EdgeNode into this
// folder (it is git-ignored), or type them in the two lines below.
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <esp_system.h>

#if __has_include("secrets.h")
#include "secrets.h"
#else
#define WIFI_SSID     "your-wifi-name"
#define WIFI_PASSWORD "your-wifi-password"
#define SERVER_URL    "https://sourcesense-4.onrender.com/api/v1/readings"
#endif

const char *resetReasonText(esp_reset_reason_t r) {
  switch (r) {
    case ESP_RST_POWERON:  return "power on (or EN pin pulled low: supply dropped out)";
    case ESP_RST_BROWNOUT: return "BROWNOUT (supply voltage dipped)";
    case ESP_RST_PANIC:    return "crash (panic)";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "watchdog";
    case ESP_RST_SW:       return "software restart";
    case ESP_RST_EXT:      return "reset pin";
    default:               return "other";
  }
}

RTC_NOINIT_ATTR uint32_t bootCount;   // survives resets that are not power-on

void setup() {
  Serial.begin(115200);
  delay(500);
  esp_reset_reason_t reason = esp_reset_reason();
  if (reason == ESP_RST_POWERON) bootCount = 0;
  bootCount++;

  Serial.println();
  Serial.println("==== SourceSense Wi-Fi power test ====");
  Serial.printf("Last restart: %s | boots since power-on: %lu\n", resetReasonText(reason), (unsigned long)bootCount);
  Serial.printf("Chip: %s rev %d, %d core(s), flash %lu KB, PSRAM %lu KB\n",
                ESP.getChipModel(), ESP.getChipRevision(), ESP.getChipCores(),
                (unsigned long)(ESP.getFlashChipSize() / 1024), (unsigned long)(ESP.getPsramSize() / 1024));
  Serial.println("Starting Wi-Fi in 2 s (this is the moment the supply is tested)...");
  delay(2000);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  for (int i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("Connected. IP %s, signal %d dBm\n", WiFi.localIP().toString().c_str(), WiFi.RSSI());
  } else {
    Serial.printf("Not connected (status %d). Check the Wi-Fi name/password and that it is 2.4 GHz.\n", WiFi.status());
  }
}

void loop() {
  static unsigned long last = 0;
  if (millis() - last < 10000) return;
  last = millis();
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi down, reconnecting...");
    WiFi.reconnect();
    return;
  }
  // One HTTPS request to the server's /health: the heaviest radio load the node makes.
  String url = String(SERVER_URL);
  int api = url.indexOf("/api/");
  url = (api > 0 ? url.substring(0, api) : url) + "/health";
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(20000);
  http.begin(client, url);
  int code = http.GET();
  http.end();
  Serial.printf("OK  uptime %lus  signal %d dBm  GET /health -> %d  free heap %lu\n",
                millis() / 1000UL, WiFi.RSSI(), code, (unsigned long)ESP.getFreeHeap());
}
