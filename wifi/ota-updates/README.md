# OTA Updates

> **Works on:** ESP32 · S2 · S3 · C3 · C6 — **not** a bare ESP32-P4  |  **Library:** FastLED (ArduinoOTA ships with the core)

**Goal:** upload new firmware over WiFi instead of USB. Once a board is in an enclosure or on a wall, this stops being a convenience and becomes the only sane way to work.

## What you'll learn

- `ArduinoOTA.begin()` / `.handle()`, and why `handle()` must run often
- Setting a hostname so the board is findable by name in the IDE
- Progress and error callbacks — without them a failure is *silent*
- **Why OTA fails until you disable WiFi modem sleep** — the non-obvious one
- Why the first upload must always go over USB

## Before you start

Fill in your WiFi credentials, then **upload this sketch over USB once**. OTA can only update a board that's already running OTA-capable firmware; it can't bootstrap itself onto a blank chip.

## Line by line

- `WiFi.setSleep(false)` — the important line. By default the ESP32's radio sleeps between beacons to save power, which adds tens to hundreds of milliseconds of latency to inbound packets. ArduinoOTA waits only **1 second** for the first chunk of data and, because of how its retry condition is written, gets **no retries** on that first chunk. Measured on real hardware, modem sleep pushed LAN latency from ~15 ms to ~95 ms with spikes past 200 ms, and every single OTA attempt failed. One line fixes it.
- `ArduinoOTA.setHostname("esp32-ota-demo")` — the name that appears under Tools → Port. Without it you're picking a bare IP address out of a list.
- `onStart` / `onProgress` / `onEnd` / `onError` — optional, and you want them anyway: the ESP32 core's own internal logging is compiled out at the default debug level, so a failed update prints **nothing at all** unless you add these.
- `ArduinoOTA.handle()` in `loop()` — services an upload in progress. It has to be called frequently; a long `delay()` or a blocking animation elsewhere in your loop will stall the transfer and fail it.

## Uploading wirelessly

1. Upload once over USB, and wait for `OTA ready` on Serial.
2. In the Arduino IDE, **Tools → Port** now lists a network port named `esp32-ota-demo`. Select it. (Give it a few seconds after boot, and make sure your computer is on the same network.)
3. Change something visible — swap `CRGB::Green` for `CRGB::Magenta` — and click Upload. No cable.

## Power matters more than you'd think

Writing flash and transmitting over WiFi at the same time is the board's peak-current moment. On the [Word Clock](https://github.com/Lonely-Binary/WordClock), running the whole panel from the dev board's USB port made OTA stall part-way through and abort every time; powering it properly made the same update succeed first try. **If OTA fails around the same point repeatedly, suspect your power supply before your code.**

## What you should see

Green LED and `OTA ready` on Serial. During a wireless upload the LED sweeps red → green with progress, then the board reboots into the new firmware.

## Troubleshooting

| Problem | Fix |
|---|---|
| No network port in the IDE | Wait a few seconds after boot; confirm the board and computer are on the same network. Discovery uses mDNS, which usually doesn't cross guest networks or VLANs. |
| `ERROR 3` (receive), fails instantly | Missing `WiFi.setSleep(false)`. |
| Stalls part-way, always around the same point | Power supply, or a weak WiFi link. |
| `ERROR 1` (begin) | Not enough space — your partition scheme needs two app partitions for OTA. |
| Upload starts then stalls | Something is blocking `loop()` between `handle()` calls. |

## Security

There's **no OTA password** here — anyone on your network could push firmware. That's a reasonable trade for a home device on a home network, but to lock it down add this before `begin()`:

```cpp
ArduinoOTA.setPassword("your-ota-password");
```

## Next

You've now covered everything the [ESP32-S3 Blueprints](https://github.com/Lonely-Binary/WordClock) products build on. Pick a Blueprint and build something real.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
