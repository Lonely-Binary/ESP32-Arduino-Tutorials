# Colour and Brightness

> **Works on:** every ESP32 with an onboard addressable RGB LED  |  **Library:** FastLED 3.6.0+

**Goal:** drive the same onboard LED with **FastLED** — the library every Lonely Binary LED product uses — and learn the one idea that makes LED animation easy: **HSV**.

## What you'll learn

- Setting FastLED up for an addressable LED, and why the colour order is `GRB`
- `CRGB` (red/green/blue) vs `CHSV` (hue/saturation/value), and when each is the right tool
- Global brightness with `setBrightness()` — and why you want it low on an onboard LED
- Why *nothing changes* until you call `FastLED.show()`

## Before you start

Install **FastLED**: Arduino IDE → Tools → Manage Libraries → search "FastLED" → Install.

## The code

See [`colour-and-brightness.ino`](colour-and-brightness.ino).

```cpp
#include <FastLED.h>
#define RGB_LED_PIN 48
#define NUM_LEDS    1
CRGB leds[NUM_LEDS];

void setup() {
  FastLED.addLeds<WS2812, RGB_LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(40);
}
```

## Line by line

- `CRGB leds[NUM_LEDS]` — your LEDs live in this array. One entry per LED; here, one. A strip or panel just makes this array bigger, and nothing else about the code changes.
- `addLeds<WS2812, RGB_LED_PIN, GRB>(...)` — the chip type, the data pin, and the **colour order**. WS2812-style LEDs want their bytes as Green-Red-Blue, so `GRB` is correct even though we think in RGB. Get this wrong and your reds come out green.
- `setBrightness(40)` — a master dimmer over everything FastLED draws, so you don't have to scale every colour by hand. On a bare board LED, keep it low; `255` is genuinely hard to look at.
- **`FastLED.show()` is what actually sends data to the LED.** Assigning `leds[0]` only changes memory. Forgetting `show()` is the single most common FastLED bug.

### RGB vs HSV

`CRGB(255, 140, 0)` is orange — but to *shift* that toward yellow you'd have to work out new values for all three channels. That's the problem HSV solves:

```cpp
leds[0] = CHSV(hue, 255, 255);
```

- **Hue** — where you are on the colour wheel, `0–255` (FastLED uses a byte, not 0–360°)
- **Saturation** — `255` vivid, `0` white
- **Value** — brightness, `255` full, `0` off

So a rainbow is a loop over one variable, and a fade is a loop over another with hue held still. Both would be fiddly in RGB. This is why the animations in the [Word Clock](https://github.com/Lonely-Binary/WordClock) firmware are written in HSV.

## What you should see

Red, green, blue, orange — then a smooth sweep through the entire colour wheel, then a slow fade to black in blue. Serial (115200) names each step as it happens.

## Try it yourself

Set `NUM_LEDS` to `1` but change `CHSV(hue, 255, 255)` to `CHSV(hue, 128, 255)` and watch the sweep turn pastel — that's saturation. Then try `setBrightness(10)` versus `setBrightness(120)` to feel the difference between *brightness* and *value*.

## Troubleshooting

| Problem | Fix |
|---|---|
| Colours are wrong (red shows green) | The colour order argument. Try `RGB` instead of `GRB`. |
| Nothing happens at all | Missing `FastLED.show()`, or the wrong pin — check [boards/](../../boards/). |
| `FastLED.h: No such file` | The library isn't installed — see "Before you start". |
| Serial Monitor blank | Tools → USB CDC On Boot → Enabled. See [hello-world](../../getting-started/hello-world/). |

## Next

[wifi/station-mode](../../wifi/station-mode/) — get the board onto your network.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
