# WiFi Station Mode

> **Works on:** ESP32 · S2 · S3 · C3 · C6 — **not** a bare ESP32-P4 (no radio; see [boards/](../../boards/))  |  **Library:** FastLED

**Goal:** get the board onto your WiFi, and see its status on the onboard LED without needing the Serial Monitor.

## What you'll learn

- What "station mode" means, and how it differs from access-point mode
- `WiFi.begin()` is **non-blocking** — it returns before anything has connected
- Polling `WiFi.status()` with a timeout, instead of waiting forever
- Reading back your IP address and signal strength
- That the ESP32 auto-reconnects on its own when a router reboots

## Before you start

Put your own network in the two lines at the top:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
```

**Never commit real credentials to a public repository.** Keep them as local edits. The [provisioning-portal](../provisioning-portal/) lesson removes hardcoded credentials entirely — which is what a real product does.

## Line by line

- `WiFi.mode(WIFI_STA)` — **st**ation mode: join someone else's network, like a phone. The alternative, `WIFI_AP`, makes the board broadcast its own network.
- `WiFi.begin(ssid, pass)` — starts the attempt and **returns straight away**. Connecting takes seconds and happens in the background, which is why the next few lines are a polling loop rather than a single call.
- `while (WiFi.status() != WL_CONNECTED && millis() < deadline)` — poll until connected, but give up after 20 seconds. Without that deadline a typo in the password hangs `setup()` forever with no explanation.
- `WiFi.localIP()` — the address your router handed out. Useful later for OTA updates and for anything that serves a web page.
- `WiFi.RSSI()` — signal strength in dBm. Closer to zero is better: **-50 is excellent, -70 is workable, -85 is trouble.**
- In `loop()`, we only *watch* the status. The ESP32's WiFi driver retries dropped connections by itself, so there's usually no need to call `begin()` again.

## What you should see

The LED pulses blue while connecting, then turns solid green. Serial (115200) prints your IP address and signal strength.

Turn your router off for a moment and the LED goes amber, then back to green on its own when the router returns.

## Troubleshooting

| Problem | Fix |
|---|---|
| LED ends up red | Check the name and password — both are case-sensitive. |
| Red every time even though the password is right | **The ESP32 cannot see 5GHz networks.** Connect it to your 2.4GHz SSID. This is the most common cause by far. |
| Connects, but drops constantly | Check `RSSI` in the Serial output. Below about -80 dBm you need to move closer or add an access point. |
| Serial Monitor blank | Tools → USB CDC On Boot → Enabled. See [hello-world](../../getting-started/hello-world/). |

## Next

[time/ntp-and-timezones](../../time/ntp-and-timezones/) — now that it's online, teach it what time it is.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
