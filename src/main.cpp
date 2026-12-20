#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <time.h>
#include "secrets.h"

const char* ntpServer = "pool.ntp.org";
const char* tzParis   = "CET-1CEST,M3.5.0,M10.5.0/3"; // Central European Time (Paris, Madrid, Berlin, Rome, etc.)

void setup() {

  Serial.begin(115200);

  // Connect to a WiFi network
  Serial.print("Connecting to ");
  Serial.println(wifi_ssid);
  WiFi.begin(wifi_ssid, wifi_password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Wifi connected.");

  // multicast DNS
  if (MDNS.begin("esp32")) {
    Serial.println("Adresse : http://esp32.local");
  }

  // Config NTP
  configTzTime(tzParis, ntpServer);

}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }
  Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
  delay(1000);
}