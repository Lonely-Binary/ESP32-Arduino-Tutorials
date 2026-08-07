# Provisioning Portal

> **Works on:** ESP32 · S2 · S3 · C3 · C6 — **not** a bare ESP32-P4  |  **Libraries:** WiFiManager (tzapu) 2.0.16+, FastLED

**Goal:** stop hardcoding WiFi credentials. The board hosts its own setup page, the user enters *their* network on their phone, and one firmware image works for everybody.

This is the lesson that turns a project into something you can hand to another person.

## What you'll learn

- **Access-point mode** — the board being a network rather than joining one
- **Captive portals** — why a setup page opens by itself when you connect
- WiFiManager's `autoConnect()`: try the saved network, otherwise open the portal
- Giving each board a stable unique name from its chip ID
- Three settings that look optional and aren't — each one fixes a real, confusing failure

## How it feels to the user

1. Power on a board that has never been set up → it becomes a WiFi network called `ESP32-Setup-XXXX`
2. Join that network from a phone → a setup page opens automatically
3. Pick your home WiFi, type the password, submit
4. The board saves it, reconnects, and from then on joins your network at every boot

## Line by line

- `ESP.getEfuseMac()` for the name — **not** `WiFi.macAddress()`. The MAC isn't populated this early in boot, so it hands back a value that changes on every reboot, and your "unique" board name isn't unique or stable. The efuse ID is burned into the chip at the factory and is readable immediately.
- `wm.setDarkMode(true)` — use the library's own theme. Injecting your own CSS looks like it works, but the scanned-network list carries its own styling and ends up black-on-black, so the user can only type an SSID and never pick one.
- `wm.setCleanConnect(true)` — makes WiFiManager disconnect before each attempt. Without it, one wrong password leaves the WiFi driver stuck mid-connect: `WiFi.scanNetworks()` starts failing, so the portal's network list renders empty, and even the *correct* password fails on the next try. Both symptoms, one cause.
- `wm.setConfigPortalTimeout(0)` — never give up and reboot. A clock that can't tell the time has nothing better to do than wait for setup.
- `wm.autoConnect(apName)` — the whole flow in one call: try saved credentials, and if that fails, start the AP and block until the user finishes.
- `wm.resetSettings()` — erases the saved network. On ESP32 this calls `WiFi.disconnect(true, true)`, which clears the credentials the WiFi driver keeps in NVS.

## What you should see

First run: the LED pulses blue and `ESP32-Setup-XXXX` appears in your phone's WiFi list. Join it, complete the form, and the board reconnects with a green LED.

Power-cycle it: straight to green, no portal — it remembered.

Type `forget` into the Serial Monitor and it wipes the network and restarts into setup mode again.

## Troubleshooting

| Problem | Fix |
|---|---|
| The setup page doesn't open by itself | Some phones suppress captive portals. Open a browser and go to `192.168.4.1`. |
| The network list is empty, only text boxes | You're missing `setCleanConnect(true)`, or you overrode the CSS. See above. |
| Correct password still fails after one wrong attempt | Same cause — `setCleanConnect(true)`. |
| Portal appears even though it worked before | Credentials were cleared, or the network is out of range. |
| A "brand new" board skips setup entirely | Re-flashing doesn't erase NVS. Use `esptool --chip esp32s3 --port <PORT> erase-flash`. |

## Where this leads

The [Word Clock](https://github.com/Lonely-Binary/WordClock) uses this exact flow, with a timezone dropdown added to the same page and its branding on it. Its "hold both buttons for 3 seconds" gesture is `resetSettings()`.

## Next

[wifi/ota-updates](../ota-updates/) — update the firmware without touching the USB cable.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
