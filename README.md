# ESP32-C3 potentiometer fan controller

An ESP32-C3 that drives a standard PC case fan from a potentiometer, and reports
its state over the LAN (web page + JSON). OTA updates are enabled, so the firmware
can be reflashed over WiFi.

## Hardware

| Item | Connection | Notes |
|---|---|---|
| ESP32-C3 (DevKitM-1 class board) | USB to `COM10` | native USB CDC, ESP32-C3 is 2.4 GHz WiFi only |
| Potentiometer | wiper -> **GPIO4**, outer legs to GND and 3.3 V | ADC1 channel; 0-3.3 V read as 0-100 % of travel |
| 12 V PC fan (4-wire) | +12 V and GND from the 12 V rail | fan GND must also be tied to board GND |
| Fan PWM control input (blue wire) | **GPIO3** | GPIO3 carries only the control signal; it cannot power the fan |

Fan behaviour: 25 Hz PWM (Intel fan spec, 20-100 Hz), 10-bit duty, 8-sample
moving average at 50 ms. Duty is clamped to 10-100 % because most 12 V fans stall
below ~10 %.

## Configuration

Everything tunable is in `src/config.h`: OTA hostname, web port, PWM pin/frequency/resolution,
pot pin, duty limits, response curve, sample interval, serial log interval. The WiFi
SSID/password are **not** there - they live in `src/secrets.h`, which is gitignored.
After a clone:

```
cp src/secrets.example.h src/secrets.h   # then fill in your SSID and password
```

Without `secrets.h` the firmware still builds and the fan still works; it just skips WiFi
and prints a warning.

## Access

- Status page: `http://192.168.40.15/` (auto-refresh 2 s) or `http://esp32c3-fan.local`
- Machine-readable state: `http://192.168.40.15/api/status`

The board has a DHCP reservation at **192.168.40.15**.

## Upload

USB (first flash, or if WiFi is unreachable):

```
pio run -t upload
```

OTA over WiFi (no USB needed, port 8266):

```
pio run -t upload --upload-port 192.168.40.15
```

To make OTA the default, set `upload_port = 192.168.40.15` in `platformio.ini`
(it currently says `COM10`).

## Known gotchas

- The WiFi module is called `net.*`, not `wifi.*`: a `wifi.h` in `src/` collides
  with the framework's `WiFi.h` on Windows (case-insensitive include lookup) and
  silently breaks the build.
- GPIO4 is ADC1, so analog reads work while WiFi is up. ADC2 pins do not.
- The framework is arduino-esp32 2.0.17 (ESP-IDF 4.4.7): use the legacy LEDC API
  (`ledcSetup` / `ledcAttachPin`), not `ledcAttach`.
- Serial output over the C3's native USB is not reliably readable from a PC
  monitor; use `/api/status` for diagnostics.
