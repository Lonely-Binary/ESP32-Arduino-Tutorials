/*
 * Preferences (NVS) — remembering things across a power cycle
 * -----------------------------------------------------------
 * Variables die when the board reboots. Preferences writes small values to
 * a reserved area of flash called NVS (Non-Volatile Storage), so settings
 * survive unplugging.
 *
 * Counts boots, and remembers a colour you can change over Serial.
 *
 * Library: FastLED 3.6.0+ (Preferences ships with the ESP32 core)
 * Works on every ESP32 — no network needed.
 */

#include <Preferences.h>
#include <FastLED.h>

#define RGB_LED_PIN 48
#define NUM_LEDS    1
CRGB leds[NUM_LEDS];

Preferences prefs;

// A "namespace" keeps your keys from colliding with other code's keys.
// Max 15 characters.
const char* NAMESPACE = "demo";

void applyColour(uint8_t hue) {
  leds[0] = CHSV(hue, 255, 255);
  FastLED.show();
}

void setup() {
  Serial.begin(115200);
  delay(300);

  FastLED.addLeds<WS2812, RGB_LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(40);

  // false = read/write. (true would open it read-only.)
  prefs.begin(NAMESPACE, false);

  // Second argument is the default, returned when the key doesn't exist yet
  // — which is exactly what happens on a brand new board.
  uint32_t boots = prefs.getUInt("boots", 0) + 1;
  uint8_t  hue   = prefs.getUChar("hue", 0);

  prefs.putUInt("boots", boots);        // written immediately, survives power loss

  Serial.printf("This board has booted %u time(s).\n", boots);
  Serial.printf("Saved hue: %u\n", hue);
  Serial.println("Type a number 0-255 and press Enter to save a new colour.");
  Serial.println("Type 'reset' to forget everything.");

  applyColour(hue);
}

void loop() {
  if (!Serial.available()) { delay(50); return; }

  String line = Serial.readStringUntil('\n');
  line.trim();

  if (line == "reset") {
    prefs.clear();                      // wipes every key in this namespace
    Serial.println("Cleared. Reboot to see the counter start again.");
    return;
  }

  int value = line.toInt();
  if (value >= 0 && value <= 255 && line.length() > 0) {
    prefs.putUChar("hue", (uint8_t)value);
    applyColour((uint8_t)value);
    Serial.printf("Saved hue %d. Unplug the board and plug it back in — it remembers.\n", value);
  } else {
    Serial.println("Please type a whole number from 0 to 255, or 'reset'.");
  }
}
