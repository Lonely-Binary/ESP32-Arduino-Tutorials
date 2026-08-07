/*
 * NTP and Timezones — what time is it, really?
 * --------------------------------------------
 * The ESP32 has no battery-backed clock: at power-on it thinks it's 1970.
 * This fetches the real time over the internet and converts it to your
 * local time, daylight saving included.
 *
 * No LED here on purpose — this lesson is pure Serial, so nothing about
 * your wiring can get in the way of seeing whether it worked.
 *
 * NOTE: does not apply to a bare ESP32-P4, which has no radio of its own.
 */

#include <WiFi.h>
#include <time.h>

// ---------------------------------------------------------------------------
// EDIT THESE
// ---------------------------------------------------------------------------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// POSIX timezone rule. This one string carries the offset AND the daylight
// saving switchover dates, so you never adjust anything twice a year.
//   "AEST-10AEDT,M10.1.0,M4.1.0/3"   Sydney / Melbourne
//   "EST5EDT,M3.2.0,M11.1.0"         US Eastern
//   "CET-1CEST,M3.5.0,M10.5.0/3"     Central Europe
//   "CST-8"                          China (no daylight saving)
//   "UTC0"                           UTC
const char* TZ_INFO = "AEST-10AEDT,M10.1.0,M4.1.0/3";

// Three servers: if the first doesn't answer, the next is tried.
// Inside mainland China use ntp.aliyun.com / cn.pool.ntp.org instead.
const char* NTP1 = "pool.ntp.org";
const char* NTP2 = "time.google.com";
const char* NTP3 = "time.cloudflare.com";

void setup() {
  Serial.begin(115200);
  delay(300);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi");
  while (WiFi.status() != WL_CONNECTED) { Serial.print('.'); delay(250); }
  Serial.println(" connected");

  // Starts the sync in the background and installs the timezone rule.
  configTzTime(TZ_INFO, NTP1, NTP2, NTP3);

  Serial.print("Waiting for NTP");
  struct tm t;
  // getLocalTime() returns false until the clock has actually been set,
  // which is exactly how you know the sync landed.
  while (!getLocalTime(&t, 500)) Serial.print('.');
  Serial.println(" done");
}

void loop() {
  struct tm t;
  if (getLocalTime(&t, 0)) {          // 0 = don't wait, just read the clock
    Serial.printf("%04d-%02d-%02d %02d:%02d:%02d  (%s)\n",
                  t.tm_year + 1900,   // tm_year counts from 1900
                  t.tm_mon + 1,       // tm_mon is 0-11
                  t.tm_mday,
                  t.tm_hour, t.tm_min, t.tm_sec,
                  t.tm_isdst > 0 ? "daylight saving" : "standard time");
  }
  delay(1000);
}
