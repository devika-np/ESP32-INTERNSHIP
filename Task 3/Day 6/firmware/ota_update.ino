
#include <WiFi.h>
#include <ArduinoOTA.h>
#include "secrets.h"

// ---------- OTA SETTINGS ----------
const char* OTA_HOSTNAME = "polyhouse-node-01";
const char* OTA_PASSWORD = "devu";

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("===========================");
  Serial.println("   NEXFORZ - DAY 6");
  Serial.println("   OTA UPDATE MODULE");
  Serial.println("===========================");

  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nWiFi connection failed!");
    return;
  }

  Serial.println("\nWiFi connected!");

  // Network information
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.print("RSSI: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");

  // ---------- OTA CONFIGURATION ----------
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);

  // OTA started
  ArduinoOTA.onStart([]() {
    Serial.println("\nOTA Update Started!");
  });

  // OTA completed
  ArduinoOTA.onEnd([]() {
    Serial.println("\nOTA Update Completed!");
  });

  // OTA progress
  ArduinoOTA.onProgress([](unsigned int progress,
                           unsigned int total) {
    Serial.printf("Progress: %u%%\r",
                  (progress * 100) / total);
  });

  // OTA error handling
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("\nOTA Error [%u]: ", error);

    if (error == OTA_AUTH_ERROR)
      Serial.println("Authentication Failed");
    else if (error == OTA_BEGIN_ERROR)
      Serial.println("Begin Failed");
    else if (error == OTA_CONNECT_ERROR)
      Serial.println("Connection Failed");
    else if (error == OTA_RECEIVE_ERROR)
      Serial.println("Receive Failed");
    else if (error == OTA_END_ERROR)
      Serial.println("End Failed");
  });

  // Start OTA service
  ArduinoOTA.begin();

  Serial.println("\nOTA Ready!");
  Serial.print("Hostname: ");
  Serial.println(OTA_HOSTNAME);
  Serial.println("Password Protection: ENABLED");
  Serial.println("Waiting for OTA updates...");
}

// ---------- LOOP ----------
void loop() {
  // Continuously handle OTA requests
  ArduinoOTA.handle();
}
