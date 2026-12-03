# ESP32-C3 potentiometer fan controller

An ESP32-C3 that drives a standard 4-wire PC case fan from a potentiometer and reports
its state over the LAN (HTML page + JSON). Firmware can be reflashed over WiFi (OTA).

## Hardware

| Item | Connection | Notes |
|---|---|---|
| ESP32-C3 module | USB to `COM10` | native USB CDC; ESP32-C3 is 2.4 GHz WiFi only |
| Potentiometer | wiper -> **GPIO4**, outer legs to GND and 3.3 V | ADC1; 0-3.3 V read as 0-100 % of travel |
| 12 V PC fan (4-wire) | +12 V and GND from the 12 V rail | fan GND must also be tied to board GND |
| Fan PWM control input (blue wire) | **GPIO3** | the pin only carries the control signal, it does not power the fan |

Fan drive: 25 kHz PWM (Intel 4-wire fan spec: 21-28 kHz target 25 kHz), 10-bit duty,
8-sample moving average at 50 ms. Duty runs 0-100 % straight from the pot; the ADC is
scaled so the measured wiper maximum (2870 mV) equals full duty. Raise
`FAN_MIN_DUTY_PCT` if your fan needs a floor to stay running.

**Verified:** at 25 Hz the fan did not respond at all; the same pin driven permanently
high spun it at full speed. 25 kHz is what the fan expects. The fan pulls its control
input up to ~5 V internally and treats anything above 0.8 V as high, so a 3.3 V GPIO
drives it fine.

## Configuration

All tuning is in `src/config.h`: PWM pin/frequency/resolution, pot pin, duty limits,
response curve, sample interval, serial log interval, OTA hostname, web port.
`TEST_HIGH_PIN` (0 by default) forces a pin to a static digital HIGH and skips PWM -
useful for bench testing a fan or a suspect pin.

WiFi credentials are **not** in `config.h`: they live in `src/secrets.h`, which is
gitignored. After a clone:

```
cp src/secrets.example.h src/secrets.h   # then fill in SSID and password
```

Without `secrets.h` the firmware still builds and the fan still runs; WiFi/OTA are
skipped and a warning is printed.

## Access

- Status page: `http://192.168.40.15/` (auto-refresh 2 s) or `http://esp32c3-fan.local`
- JSON state: `http://192.168.40.15/api/status`
- Force a fixed duty for testing: `http://192.168.40.15/set?duty=50`
  (`duty=0..100`, `duty=auto` returns control to the potentiometer)

The board has a DHCP reservation at **192.168.40.15**.

## Upload

OTA over WiFi (default, port 8266, no USB needed):

```
pio run -t upload
```

First flash, or if the board has no network: comment out `upload_port` in
`platformio.ini` and use USB:

```
pio run -t upload --upload-port COM10
```

## Gotchas

- The WiFi module is named `net.*`, not `wifi.*`: a `wifi.h` in `src/` collides with the
  framework's `WiFi.h` on Windows (case-insensitive include lookup) and silently breaks
  the build.
- GPIO4 is ADC1, so analog reads work while WiFi is up; ADC2 pins do not.
- Framework is arduino-esp32 2.0.17 (ESP-IDF 4.4.7): use the legacy LEDC API
  (`ledcSetup` / `ledcAttachPin`), not `ledcAttach`.
- GPIO2, GPIO8 and GPIO9 are strapping pins read at reset - do not attach the fan to them.
- Serial output over the C3's native USB is not reliably readable from a PC monitor;
  use `/api/status` for diagnostics.
