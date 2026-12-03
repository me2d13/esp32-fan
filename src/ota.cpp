#include "ota.h"
#include "config.h"

#include <ArduinoOTA.h>

static bool started = false;

void otaInit() {
  ArduinoOTA.setHostname(OTA_NAME);
  ArduinoOTA.onStart([]() { Serial.println("OTA: update starting"); });
  ArduinoOTA.onEnd([]() { Serial.println("OTA: update finished - rebooting"); });
  ArduinoOTA.onError([](ota_error_t error) {
    const char *reason = "unknown";
    if (error == OTA_AUTH_ERROR)    reason = "auth";
    else if (error == OTA_BEGIN_ERROR)  reason = "begin";
    else if (error == OTA_CONNECT_ERROR) reason = "connect";
    else if (error == OTA_RECEIVE_ERROR) reason = "receive";
    else if (error == OTA_END_ERROR)     reason = "end";
    Serial.printf("OTA error %u: %s\n", error, reason);
  });
}

void otaStart() {
  if (started) return;
  started = true;
  ArduinoOTA.begin();
}

void otaHandle() {
  if (started) ArduinoOTA.handle();
}
