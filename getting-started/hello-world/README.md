# Hello World

> **Works on:** every ESP32 with an onboard addressable RGB LED  |  **Pin:** `RGB_LED_PIN` — see [boards/](../../boards/)

**Goal:** get a sketch onto the board and see two kinds of proof that it's alive — a blinking colour and text in the Serial Monitor. Nothing to install, nothing to wire.

## What you'll learn

- The Arduino `setup()` / `loop()` shape
- `Serial` for printing from the board back to your computer
- `rgbLedWrite()` — the ESP32 core's built-in driver for the onboard addressable LED, no library required
- **Why the Serial Monitor is blank by default on an ESP32-S3** — the single most common first-hour confusion

## Before you start

1. Arduino IDE → Tools → Board → **ESP32S3 Dev Module**
2. Arduino IDE → Tools → **USB CDC On Boot** — and the right answer depends on which USB port you plugged into. Look at the port name in Tools → Port:

   | Port looks like | You're on | Set USB CDC On Boot to |
   |---|---|---|
   | `usbmodem…` (macOS) / no extra driver needed | the chip's **native USB** | **Enabled** |
   | `wchusbserial…`, `usbserial…`, `SLAB_USBtoUART` | a **USB-serial bridge** (CH340/CH343/CP210x) | **Disabled** |

   Get this backwards and the Serial Monitor stays completely blank while your sketch runs perfectly. Both settings are "correct" — they just send `Serial` to different places.
3. Tools → Port → pick the port that appears when you plug the board in
4. Use a USB-C **data** cable. Charge-only cables power the board but never show a port.

## The code

See [`hello-world.ino`](hello-world.ino).

```cpp
#define RGB_LED_PIN 48

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("Hello from the ESP32-S3!");
}

void loop() {
  rgbLedWrite(RGB_LED_PIN, 40, 0, 0);   // red
  delay(500);
  rgbLedWrite(RGB_LED_PIN, 0, 40, 0);   // green
  delay(500);
  rgbLedWrite(RGB_LED_PIN, 0, 0, 40);   // blue
  delay(500);
}
```

## Line by line

- `#define RGB_LED_PIN 48` — the onboard LED's data pin on the Lonely Binary ESP32-S3. This is the only line you change for a different board.
- `setup()` runs once at power-on; `loop()` runs over and over forever. Every Arduino sketch is these two functions.
- `Serial.begin(115200)` — opens the serial link at 115200 baud. **The Serial Monitor must be set to the same number** or you'll get gibberish.
- `delay(300)` after `begin()` — on a native-USB board the link takes a moment to enumerate. Without this, your very first `println` can vanish before anyone is listening.
- `rgbLedWrite(pin, r, g, b)` — drives one addressable LED. It's built into the ESP32 core, so no library. Values are 0–255 per channel; `40` is used here because this LED at `255` is genuinely painful to look at.
- `delay(500)` — pause half a second. Simple, and fine here. (`delay()` blocks everything; later lessons show why that eventually matters.)

## What you should see

The onboard LED cycling red → green → blue, half a second each. Open **Tools → Serial Monitor** at **115200 baud**: `Hello from the ESP32-S3!` once, then `...still running` about every 1.5 seconds.

## Try it yourself

Change `40` to `120` and re-upload to see the brightness difference. Then try `rgbLedWrite(RGB_LED_PIN, 40, 40, 0)` — mixing red and green gives you yellow, which is the whole idea behind the next lesson.

## Troubleshooting

| Problem | Fix |
|---|---|
| **Serial Monitor is completely blank** | The **USB CDC On Boot** setting doesn't match your port — flip it and re-upload. See the table above. Verified both ways on real hardware: native USB needs it *Enabled*, a CH343 bridge needs it *Disabled*. This is not your code's fault and it catches nearly everyone. |
| Serial shows garbled characters | The monitor's baud rate doesn't match `Serial.begin(115200)`. |
| No port in the Tools → Port list | Charge-only cable, or another program is holding the port. Try a different cable first — it's usually the cable. |
| Upload fails with "Failed to connect" | Unplug, hold **BOOT**, plug back in, release, then upload again. |
| LED never lights | Your board may not have an addressable RGB LED, or it's on a different pin — check [boards/](../../boards/). |

## Next

[leds/colour-and-brightness](../../leds/colour-and-brightness/) — proper colour handling, and why HSV makes rainbows trivial.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
