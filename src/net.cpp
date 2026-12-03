#include "net.h"
#include "config.h"

static const uint32_t RECONNECT_MS = 5000;
static uint32_t lastTry = 0;

bool netConfigured() {
  return strlen(WIFI_SSID) > 0 && strcmp(WIFI_SSID, "CHANGE_ME") != 0;
}

bool netConnected() {
  return WiFi.isConnected();
}

void netConnect() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  for (int i = 0; i < 20 && !WiFi.isConnected(); i++) delay(500);
  if (WiFi.isConnected()) {
    Serial.println("WiFi connected: http://" + WiFi.localIP().toString() + ":" + String(WEB_PORT));
  } else {
    Serial.println("WiFi connection failed - retrying in the background.");
  }
}

void netMaintain() {
  if (WiFi.isConnected()) return;
  if (millis() - lastTry < RECONNECT_MS) return;
  lastTry = millis();
  Serial.println("WiFi: reconnecting to " + String(WIFI_SSID));
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}
