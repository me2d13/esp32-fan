#include "web.h"
#include "config.h"
#include "fan.h"

#include <WiFi.h>
#include <WebServer.h>

static WebServer server(WEB_PORT);
static bool started = false;

static String statusJson() {
  String j;
  j += "{\"pot_mv\":";        j += String(fanPotMv());
  j += ",\"pot_pct\":";       j += String(fanPotPct());
  j += ",\"fan_duty_pct\":";  j += String(fanDutyPct());
  j += ",\"override_pct\":";  j += String(fanOverridePct());
  j += ",\"fan_duty_raw\":";  j += String(fanDutyRaw());
  j += ",\"ledc_max\":";      j += String(fanLedcMax());
  j += ",\"pwm_freq_hz\":";   j += String(fanPwmFreqHz());
  j += ",\"pwm_mode\":";      j += (TEST_HIGH_PIN > 0 ? "\"static-high\"" : "\"pwm\"");
  j += ",\"uptime_s\":";      j += String(millis() / 1000);
  j += ",\"heap_free\":";     j += String(ESP.getFreeHeap());
  j += ",\"wifi_connected\":"; j += (WiFi.isConnected() ? "true" : "false");
  j += ",\"wifi_rssi\":";     j += String(WiFi.RSSI());
  j += ",\"ip\":\"";          j += WiFi.localIP().toString();
  j += "\"}";
  return j;
}

static String statusPage() {
  String h;
  h += R"html(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta http-equiv="refresh" content=")html";
  h += String(PAGE_REFRESH_S);
  h += R"html(">
<title>ESP32-C3 fan controller</title>
<style>
  body{font-family:system-ui,sans-serif;margin:1.5rem auto;max-width:34rem;padding:0 1rem;color:#111}
  h1{font-size:1.1rem}
  table{border-collapse:collapse;width:100%;font-size:.95rem}
  th,td{padding:.45rem .6rem;border-bottom:1px solid #ddd;text-align:left}
  th{color:#555;font-weight:600}
  .bar{height:10px;border-radius:5px;background:#e5e7eb}
  .bar i{display:block;height:100%;border-radius:5px;background:#2563eb}
  .note{color:#666;font-size:.85rem}
</style>
</head>
<body>
<h1>Potentiometer fan controller - )html";
  h += String(OTA_NAME);
  h += R"html(</h1>
<table>
  <tr><th>Potentiometer</th><td>)html";
  h += String(fanPotMv());
  h += " mV (";
  h += String(fanPotPct());
  h += R"html(%)</td></tr>
  <tr><th>Fan duty</th><td>)html";
  h += String(fanDutyPct());
  h += " % (raw ";
  h += String(fanDutyRaw());
  h += "/";
  h += String(fanLedcMax());
  h += R"html(, )html";
  h += String(fanPwmFreqHz());
  h += R"html( Hz)</td></tr>
  <tr><th></th><td class="bar"><i style="width:)html";
  h += String(fanDutyPct());
  h += R"html(%"></i></td></tr>
  <tr><th>Mode</th><td>)html";
  if (fanOverridePct() < 0) {
    h += "potentiometer";
  } else {
    h += "manual " + String(fanOverridePct()) + " %";
  }
  h += R"html(</td></tr>
  <tr><th>Test</th><td class="note">
    <a href="/set?duty=0">0%</a> -
    <a href="/set?duty=25">25%</a> -
    <a href="/set?duty=50">50%</a> -
    <a href="/set?duty=75">75%</a> -
    <a href="/set?duty=100">100%</a> -
    <a href="/set?duty=auto">pot</a>
  </td></tr>
  <tr><th>WiFi</th><td>)html";
  h += WiFi.localIP().toString();
  h += R"html( RSSI )html";
  h += String(WiFi.RSSI());
  h += R"html( dBm</td></tr>
  <tr><th>Uptime</th><td>)html";
  h += String(millis() / 1000);
  h += R"html( s, free heap )html";
  h += String(ESP.getFreeHeap());
  h += R"html( B</td></tr>
</table>
<p class="note">JSON: <a href="/api/status">/api/status</a></p>
</body>
</html>)html";
  return h;
}

void webInit() {
  server.on("/", []() { server.send(200, "text/html", statusPage()); });
  server.on("/api/status", []() { server.send(200, "application/json", statusJson()); });
  server.on("/set", []() {
    const String duty = server.arg("duty");
    int32_t percent = (duty == "auto") ? -1 : duty.toInt();
    if (percent < 0 || percent > 100) percent = -1;
    fanOverride(percent);
    server.send(200, "text/html", statusPage());
  });
}

void webStart() {
  if (started) return;
  started = true;
  server.begin();
}

void webHandle() {
  if (started) server.handleClient();
}
