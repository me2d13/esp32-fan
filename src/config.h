#ifndef CONFIG_H
#define CONFIG_H

// WiFi credentials live in src/secrets.h, which is gitignored.
// Copy src/secrets.example.h to src/secrets.h after a fresh clone.
#ifdef __has_include
#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "src/secrets.h missing: copy src/secrets.example.h to src/secrets.h"
#define WIFI_SSID     "CHANGE_ME"
#define WIFI_PASSWORD "CHANGE_ME"
#endif
#endif

// ESP32-C3 is 2.4 GHz only - a 5 GHz network will not be found.
#define OTA_NAME        "esp32c3-fan"     // http://esp32c3-fan.local
#define WEB_PORT        80

// Fan / PWM ---------------------------------------------------------------
// Bench test: a value > 0 drives that GPIO as a plain digital HIGH and skips PWM
// entirely. Set back to 0 for normal potentiometer control.
#define TEST_HIGH_PIN   0
// GPIO2, GPIO8 and GPIO9 are strapping pins (read at reset) - avoid them.
// GPIO0, 1, 3, 4, 5, 6, 7, 10 are free general-purpose pins.
#define PWM_PIN         3        // GPIO3 -> fan PWM control input (blue wire)
#define PWM_FREQ_HZ     25000    // Intel 4-wire fan spec: 21-28 kHz, target 25 kHz
#define PWM_RESOLUTION  10       // duty steps = 2^10 = 1024
#define FAN_MIN_DUTY_PCT 0       // 0 = fan fully off; raise if your fan needs a floor
#define FAN_MAX_DUTY_PCT 100
#define FAN_CURVE       1.0      // 1.0 = linear, >1 slow at bottom, <1 fast at bottom

// Potentiometer / ADC -----------------------------------------------------
#define POT_PIN         4        // GPIO4, pot wiper 0 - 3.3 V
#define ADC_MV_FULL     2870     // measured wiper max (2876 mV) = 100 % of travel
#define ADC_SAMPLES     8        // moving-average window
#define ADC_INTERVAL_MS 50       // one ADC sample every 50 ms
#define ADC_ATTENUATION ADC_11db

// Diagnostics -------------------------------------------------------------
#define SERIAL_LOG_MS   2000     // status line on the serial monitor
#define PAGE_REFRESH_S  2        // web page auto-refresh

#endif // CONFIG_H
