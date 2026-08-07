/*
 * Colour and Brightness — RGB vs HSV
 * ----------------------------------
 * Same onboard LED as the last lesson, but driven with FastLED, the library
 * every Lonely Binary LED product uses. Shows why HSV is the better way to
 * think about colour once you want anything to move or fade.
 *
 * Library: FastLED 3.6.0+  (Tools -> Manage Libraries -> "FastLED")
 * Board  : ESP32S3 Dev Module, USB CDC On Boot -> Enabled
 */

#include <FastLED.h>

#define RGB_LED_PIN 48    // Lonely Binary ESP32-S3. Others: see ../../boards/
#define NUM_LEDS    1     // just the one onboard LED
#define BRIGHTNESS  40    // 0-255, applied to everything FastLED draws

CRGB leds[NUM_LEDS];

void showFor(CRGB colour, const char* name, uint16_t ms) {
  leds[0] = colour;
  FastLED.show();
  Serial.printf("%s\n", name);
  delay(ms);
}

void setup() {
  Serial.begin(115200);
  delay(300);

  // WS2812-style LEDs expect their bytes in Green-Red-Blue order, which is
  // why GRB is spelled out here rather than RGB.
  FastLED.addLeds<WS2812, RGB_LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
}

void loop() {
  // 1. Named colours — easy to read, fine when the colour never changes.
  showFor(CRGB::Red,   "CRGB::Red",   600);
  showFor(CRGB::Green, "CRGB::Green", 600);
  showFor(CRGB::Blue,  "CRGB::Blue",  600);

  // 2. The same idea by hand: CRGB(red, green, blue), each 0-255.
  showFor(CRGB(255, 140, 0), "CRGB(255,140,0) - orange", 600);

  // 3. HSV: hue, saturation, value. Walking hue 0->255 walks the whole
  //    colour wheel, which in RGB would mean juggling three numbers at once.
  Serial.println("HSV sweep...");
  for (uint8_t hue = 0; hue < 255; hue++) {
    leds[0] = CHSV(hue, 255, 255);   // full saturation, full value
    FastLED.show();
    delay(12);
  }

  // 4. Fading is just the value channel, with hue held still.
  Serial.println("fade out...");
  for (int v = 255; v >= 0; v -= 3) {
    leds[0] = CHSV(160, 255, v);     // 160 is roughly blue
    FastLED.show();
    delay(8);
  }
  delay(400);
}
