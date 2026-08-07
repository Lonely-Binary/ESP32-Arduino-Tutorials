# Lonely Binary ESP32-S3

The board these lessons are written for.

## What you need to know

| | |
|---|---|
| **Chip** | ESP32-S3 (dual-core Xtensa LX7, WiFi + Bluetooth LE) |
| **Onboard RGB LED** | **GPIO 48** — addressable WS2812-style, so colour is data, not three pins |
| **USB** | Native USB-C on the board itself, no separate USB-serial chip |
| **Board setting** | Arduino IDE → Tools → Board → **ESP32S3 Dev Module** (`esp32:esp32:esp32s3`) |

Every sketch in these tutorials starts with:

```cpp
#define RGB_LED_PIN 48   // Lonely Binary ESP32-S3
```

That's the only board-specific line.

## Serial output: the one setting that trips everyone up

Because the USB port belongs to the chip rather than to a separate serial chip, the core has to be told to send `Serial` there. **By default it isn't** — it goes to the UART pins instead, and the Serial Monitor stays completely blank even though your sketch is running perfectly.

**Arduino IDE → Tools → USB CDC On Boot → Enabled**

With `arduino-cli`, the equivalent is an FQBN option:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc <sketch>
```

If you ever see a board that "won't print anything", check this before you suspect your code.

## No buttons

This board has no user button wired for general use. Lessons that need button input live in the product repos that actually ship buttons — for example [Word Clock](https://github.com/Lonely-Binary/WordClock), which has two.

The BOOT button is deliberately left alone here: it's part of the flashing sequence, and teaching beginners to double-purpose it invites confusing failures.

## Powering it

For these lessons the USB-C port on the board is all you need — it powers the chip and the onboard LED comfortably.

Products built on this board may add their own power input. The [Word Clock](https://github.com/Lonely-Binary/WordClock), for instance, has a second USB-C on its base for the LED panel, because 114 LEDs draw far more than a board's USB port should supply.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
