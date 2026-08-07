# NTP and Timezones

> **Works on:** ESP32 · S2 · S3 · C3 · C6 — **not** a bare ESP32-P4  |  **No extra libraries**

**Goal:** get the real, correct local time onto a board that has no clock of its own — with daylight saving handled for you rather than by hand.

## What you'll learn

- Why the ESP32 thinks it's 1970 every time you power it on
- `configTzTime()` — one call that sets both the NTP servers and the timezone
- **POSIX timezone strings**, which encode the offset *and* the daylight-saving rules
- `getLocalTime()`, and how its return value tells you whether the sync has landed
- The two classic `struct tm` traps: `tm_year` counts from 1900, `tm_mon` starts at 0

## Before you start

Fill in your WiFi, then set `TZ_INFO` for where you are. A few:

| Where | `TZ_INFO` |
|---|---|
| Sydney / Melbourne | `AEST-10AEDT,M10.1.0,M4.1.0/3` |
| US Eastern | `EST5EDT,M3.2.0,M11.1.0` |
| US Pacific | `PST8PDT,M3.2.0,M11.1.0` |
| UK | `GMT0BST,M3.5.0/1,M10.5.0` |
| Central Europe | `CET-1CEST,M3.5.0,M10.5.0/3` |
| India | `IST-5:30` |
| China | `CST-8` |
| UTC | `UTC0` |

## How to read a POSIX timezone string

`EST5EDT,M3.2.0,M11.1.0` looks like line noise, but it's three parts:

- `EST5` — standard time is called EST and is **5 hours behind UTC**. (The sign is backwards from what you'd expect: positive means *west* of UTC.)
- `EDT` — the daylight-saving name, assumed to be one hour ahead unless stated.
- `M3.2.0,M11.1.0` — daylight saving runs from **M**onth 3, week 2, day 0 (Sunday) to Month 11, week 1, Sunday.

Get this right once and the clock corrects itself twice a year forever. That's the whole reason to use a rule rather than a fixed `+10` offset.

## Line by line

- `configTzTime(TZ_INFO, NTP1, NTP2, NTP3)` — kicks off an NTP sync in the background against up to three servers, and installs the timezone rule so everything you read afterwards is already local.
- `while (!getLocalTime(&t, 500))` — `getLocalTime()` returns `false` while the clock is still unset, so this loop *is* the "has it synced yet" test. The `500` is how many milliseconds to wait per attempt.
- `getLocalTime(&t, 0)` in the loop — the `0` means "don't wait, just read what we have". The ESP32 keeps its own clock ticking between syncs, and SNTP quietly re-syncs about once an hour to correct drift.
- `t.tm_year + 1900` and `t.tm_mon + 1` — `struct tm` is a C standard from 1989: years count from 1900 and months from 0. Forgetting these gives you the year 126 and an off-by-one month.
- `t.tm_isdst` — greater than zero when daylight saving is currently in effect, which is a nice way to prove your rule works.

## What you should see

Serial (115200): WiFi dots, then NTP dots, then a correct local timestamp once per second — including a `daylight saving` / `standard time` marker.

Check it against your phone. If they disagree by a whole number of hours, `TZ_INFO` is wrong.

## Troubleshooting

| Problem | Fix |
|---|---|
| Stuck on "Waiting for NTP" | Some networks block NTP (UDP port 123). Try a different network or server. |
| Time is off by exact hours | `TZ_INFO` doesn't match where you are. |
| Time off by exactly one hour, seasonally | You used a fixed offset (`EST5`) rather than a full rule with DST dates. |
| Inside mainland China it never syncs | Use `ntp.aliyun.com` and `cn.pool.ntp.org` — the global servers are unreliable there. |

## Next

[storage/preferences-nvs](../../storage/preferences-nvs/) — make the board remember things across a power cycle.

---

*Part of the **Lonely Binary** ESP32 tutorials.*
