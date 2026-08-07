/*
 * Provisioning Portal — let the user enter their own WiFi
 * -------------------------------------------------------
 * Hardcoded credentials are fine for your own bench and useless for a
 * product: you can't ship one firmware image to everyone if it has your
 * WiFi password baked in.
 *
 * Instead, when the board has no saved network it becomes an access point
 * called "ESP32-Setup-XXXX". Connect a phone to it, a setup page opens by
 * itself, you type your WiFi in, and the board saves it and reboots into
 * normal operation. No app, no recompiling.
 *
 * LED: blue pulse = setup mode     green = connected
 *
 * Libraries: WiFiManager (tzapu) 2.0.16+, FastLED 3.6.0+
 * NOTE: does not apply to a bare ESP32-P4.
 */

#include <WiFi.h>
#include <WiFiManager.h>
#include <FastLED.h>

#define RGB_LED_PIN 48
#define NUM_LEDS    1
CRGB leds[NUM_LEDS];

WiFiManager wm;
String apName;

void led(CRGB c) { leds[0] = c; FastLED.show(); }

void setup() {
  Serial.begin(115200);
  delay(300);

  FastLED.addLeds<WS2812, RGB_LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(40);
  led(CRGB(0, 0, 120));

  // A name unique to this chip, so two boards in one room don't collide.
  // Read from efuse rather than WiFi.macAddress(): the MAC isn't reliable
  // this early in boot, and would give a different name on every reboot.
  char buf[24];
  snprintf(buf, sizeof(buf), "ESP32-Setup-%04X", (uint16_t)(ESP.getEfuseMac() & 0xFFFF));
  apName = String(buf);

  wm.setDarkMode(true);          // the library's own theme; hand-rolled CSS
                                 // does NOT reach its scanned-network list
  wm.setConfigPortalTimeout(0);  // stay in setup mode until configured
  wm.setConnectTimeout(15);

  // Without this, a failed attempt leaves the WiFi driver stuck: the portal's
  // network list stops rendering, and even a correct password then fails.
  wm.setCleanConnect(true);

  Serial.printf("If no network is saved, join \"%s\" and follow the page.\n", apName.c_str());

  // Blocks: tries the saved network, otherwise opens the portal and waits.
  if (wm.autoConnect(apName.c_str())) {
    led(CRGB::Green);
    Serial.printf("Connected. IP: %s\n", WiFi.localIP().toString().c_str());
  } else {
    led(CRGB::Red);
    Serial.println("Setup did not complete.");
  }
}

void loop() {
  // Hold the board's BOOT button while resetting to reach this in a real
  // product you'd use a dedicated button. Here, type "forget" over Serial.
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "forget") {
      Serial.println("Erasing saved WiFi and restarting...");
      wm.resetSettings();      // clears the stored credentials
      delay(300);
      ESP.restart();
    }
  }
  delay(100);
}
