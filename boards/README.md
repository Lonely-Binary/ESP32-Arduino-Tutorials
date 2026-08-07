# Boards

Every lesson here is written for the **[Lonely Binary ESP32-S3](lonely-binary-esp32-s3.md)** and keeps its board-specific values in one `#define` at the top of the sketch. Using a different board? Change that one line.

## The pin most lessons care about

Almost every lesson uses the onboard addressable RGB LED, because it's the one output every modern ESP32 dev board has without wiring anything up.

| Board | Onboard RGB LED | Notes |
|---|---|---|
| **Lonely Binary ESP32-S3** | **GPIO 48** | The default in every sketch here |
| Espressif ESP32-S3-DevKitC-1 | GPIO 48 | Same pin |
| Espressif ESP32-C6-DevKitC-1 | GPIO 8 | |
| Seeed XIAO ESP32-C3 | *none* | Has a plain LED on GPIO 8, inverted (LOW = on) |
| Classic ESP32 DevKit | *none* | Usually a plain LED on GPIO 2 |

If your board has a plain single-colour LED instead of an addressable one, `rgbLedWrite()` won't do anything — use `pinMode()` + `digitalWrite()` and treat "colour" lessons as read-only.

Not sure what your board has? Check its schematic or silkscreen for a part like **WS2812**, **SK6812** or a pin labelled `RGB`.

## Chip differences that actually matter

These lessons are chip-agnostic wherever the ESP32 family genuinely agrees. Where it doesn't, the lesson says so at the top. The big ones:

| | ESP32 | S2 | S3 | C3 | C6 | P4 |
|---|---|---|---|---|---|---|
| WiFi | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ **see below** |
| Bluetooth | ✅ | ❌ | ✅ | ✅ | ✅ | ❌ |
| Native USB (no USB-serial chip) | ❌ | ✅ | ✅ | ✅ | ✅ | ✅ |

**The ESP32-P4 has no built-in WiFi or Bluetooth.** It reaches a network only through a companion chip — an ESP32-C6, for example — over SPI/SDIO/UART using ESP-Hosted or ESP-AT. Everything under `wifi/` assumes a chip with its own radio, so on a bare P4 those lessons don't apply.

**Native USB changes how Serial behaves.** On the S2/S3/C3/C6/P4 the USB port is part of the chip itself, so `Serial` can be routed either to that USB port or to the old UART pins. If your Serial Monitor is silent, that's almost always the cause — see [getting-started/hello-world](../getting-started/hello-world/) for the fix.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
