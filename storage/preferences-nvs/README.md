# Preferences (NVS)

> **Works on:** every ESP32, including the P4 — no network needed  |  **Library:** FastLED (Preferences ships with the core)

**Goal:** make the board remember something after it loses power. This is the difference between a demo and a product: a device that forgets its settings every time it's unplugged is not one anyone wants to own.

## What you'll learn

- What **NVS** is, and why it's not the same as the flash your sketch lives in
- `Preferences` — open a namespace, `put` values, `get` them back with a default
- Why the "default" argument is the whole trick for first-boot handling
- `clear()` for a factory reset

## The idea

Ordinary variables live in RAM and vanish at power-off. **NVS (Non-Volatile Storage)** is a small reserved area of flash for exactly this: key/value pairs that survive reboots, re-flashing your sketch, and being unplugged for a year.

It's meant for *settings* — a WiFi password, a chosen colour, a boot counter — not for logging. Flash wears out after many write cycles, so write when something changes, not in a loop.

## Line by line

- `prefs.begin("demo", false)` — opens a **namespace**, max 15 characters. Namespaces stop your keys colliding with those of libraries that also use NVS. `false` means read/write.
- `prefs.getUInt("boots", 0)` — reads the key, returning `0` **if it doesn't exist yet**. That default is how you handle a brand new board without any special "is this the first boot?" logic.
- `prefs.putUInt("boots", boots)` — writes it. There's no `commit()` to remember; it's stored before the call returns.
- Types are explicit: `putUInt`/`getUInt`, `putUChar`/`getUChar`, plus `putString`, `putBool`, `putFloat` and friends. **Read a key with the same type you wrote it with**, or you'll get the default back instead.
- `prefs.clear()` — erases every key in this namespace only. This is the operation behind a "factory reset" button.

## What you should see

Serial (115200) reports the boot count, which goes up by one each time you unplug and reconnect. Type a number 0–255 and the LED changes colour — then unplug the board, plug it back in, and **the colour comes back**. Type `reset` to wipe it.

## Where this leads

The [Word Clock](https://github.com/Lonely-Binary/WordClock) uses exactly this to remember your timezone, and to record whether the unit has ever been set up — which is how it knows to run its factory LED test only on a genuinely new board. Its "hold both buttons for 3 seconds" reset is a `clear()` call.

One caveat learned the hard way there: **re-flashing a sketch does not erase NVS.** A board that was set up once will still have its old WiFi credentials after you upload new firmware, which can make a "brand new" unit behave as though it's already configured. To wipe it properly:

```bash
esptool --chip esp32s3 --port <YOUR_PORT> erase-flash
```

## Troubleshooting

| Problem | Fix |
|---|---|
| Value always comes back as the default | You're reading with a different type than you wrote (e.g. `putUChar` then `getUInt`). |
| `begin()` returns false | Namespace name is longer than 15 characters. |
| Values survive a re-flash and you didn't expect it | That's correct behaviour — see the note above. |

## Next

[wifi/provisioning-portal](../../wifi/provisioning-portal/) — stop hardcoding WiFi credentials altogether.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
