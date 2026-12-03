// ESP32-C3 potentiometer fan controller.
// main.cpp only orchestrates: ADC -> PWM, WiFi, web diagnostics, OTA.
// Wiring: fan 12 V and GND from the 12 V rail, fan GND also tied to board GND;
// GPIO3 drives the fan's PWM control input (blue wire) - it cannot power the fan.

#include <Arduino.h>

#include "config.h"
#include "fan.h"
#include "net.h"
#include "web.h"
#include "ota.h"

static bool netReady = false;

static void bringUpNetwork() {
  if (netReady) return;
  netReady = true;
  webStart();
  otaStart();
  Serial.println("Diagnostics at http://" + WiFi.localIP().toString() + ":" + String(WEB_PORT) +
                 " (mDNS: http://" + String(OTA_NAME) + ".local)");
}

static void logStatus() {
  Serial.printf("pot=%4u mV (%2u%%)  fan=%2u%%  raw=%4u  heap=%u\n",
                fanPotMv(), fanPotPct(), fanDutyPct(), fanDutyRaw(), ESP.getFreeHeap());
}

void setup() {
  Serial.begin(115200);

  fanInit();
  webInit();
  otaInit();

  if (!netConfigured()) {
    Serial.println("WiFi not configured: copy src/secrets.example.h to src/secrets.h and fill it in.");
    Serial.println("Fan control still works (GPIO4 in, GPIO3 out).");
  } else {
    netConnect();
    bringUpNetwork();
  }
}

void loop() {
  static uint32_t lastSample = 0;
  static uint32_t lastLog    = 0;

  // core: pot reading -> fan duty
  if (millis() - lastSample >= ADC_INTERVAL_MS) {
    lastSample = millis();
    fanUpdate();
  }

  if (netConfigured()) {
    netMaintain();
    if (netConnected()) {
      bringUpNetwork();
      webHandle();
      otaHandle();
    }
  }

  if (millis() - lastLog >= SERIAL_LOG_MS) {
    lastLog = millis();
    logStatus();
  }
}
