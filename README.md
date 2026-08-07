# ESP32 Arduino Tutorials

Short, self-contained lessons for the **ESP32 family** in Arduino/C++ — each one teaches a single idea, with a sketch you can compile and a line-by-line explanation of *why* it's written that way.

Written and maintained by **[Lonely Binary](https://github.com/Lonely-Binary)**, and used as the foundation for the [ESP32-S3 Blueprints](#blueprint-paths) product series.

> Prefer Python? The same ground is covered in **[ESP32-MicroPython-Tutorials](https://github.com/Lonely-Binary/ESP32-MicroPython-Tutorials)**.

## How this repo is organised

Folders group lessons **by topic**, not by lesson number. There's no single correct order to learn the ESP32 in — someone building a sensor logger needs I²C and may never touch NTP — so the sequence lives in the **paths** below, and folder names stay stable so links never rot.

```
getting-started/   first upload, serial output, the onboard LED
leds/              colour, brightness, animation
wifi/              joining a network, self-serve setup, wireless updates
time/              NTP and timezones
storage/           keeping settings across reboots
boards/            per-chip pin maps and quirks
```

## Start here

New to the ESP32? This takes about 45 minutes and gets you to a board that's online and knows the time:

1. [getting-started/hello-world](getting-started/hello-world/) — upload your first sketch, light the onboard LED
2. [leds/colour-and-brightness](leds/colour-and-brightness/) — RGB vs HSV, and why HSV makes rainbows easy
3. [wifi/station-mode](wifi/station-mode/) — join your WiFi
4. [time/ntp-and-timezones](time/ntp-and-timezones/) — get the real time, in your timezone

Then, when you want a device other people can actually use:

5. [storage/preferences-nvs](storage/preferences-nvs/) — remember settings across a power cycle
6. [wifi/provisioning-portal](wifi/provisioning-portal/) — let users enter their own WiFi, no recompiling
7. [wifi/ota-updates](wifi/ota-updates/) — update firmware over WiFi instead of USB

## Blueprint paths

Each **ESP32-S3 Blueprint** — a finished product you build and keep — names the lessons it depends on, so you only learn what that build needs:

| Blueprint | Path |
|---|---|
| **[No.01 Word Clock](https://github.com/Lonely-Binary/WordClock)** | hello-world → colour-and-brightness → station-mode → ntp-and-timezones → preferences-nvs → provisioning-portal → ota-updates |

## What you need

- An ESP32 board. The sketches default to the **[Lonely Binary ESP32-S3](boards/lonely-binary-esp32-s3.md)**, which has an addressable RGB LED on **GPIO 48** — the one pin most lessons care about. Using something else? See [boards/](boards/) and change the one `#define` at the top of the sketch.
- **Arduino IDE** (or `arduino-cli`) with the ESP32 board package installed.
- A USB-C **data** cable — charge-only cables are the single most common reason a board doesn't show up.

Per-lesson library requirements are listed in that lesson's README. Nothing here needs external components unless a lesson says so.

## A note on chips

These lessons are written to be chip-agnostic wherever the ESP32 family genuinely agrees, and each lesson states which chips it applies to. The differences that matter are collected in [boards/](boards/) rather than scattered through the text.

One difference is big enough to call out here: **the ESP32-P4 has no built-in WiFi or Bluetooth.** It reaches a network only through a companion chip (an ESP32-C6, say) over SPI/SDIO/UART. Everything in `wifi/` therefore assumes a chip with its own radio.

---

*Maintained by **Lonely Binary**. If these lessons helped, the [ESP32-S3 Blueprints](https://github.com/Lonely-Binary/WordClock) series is where they came from — finished products that teach you the chip while you build them.*
