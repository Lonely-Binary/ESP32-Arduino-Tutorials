/*
 * OTA Updates — upload firmware over WiFi
 * ---------------------------------------
 * Once this is running, the board shows up in the Arduino IDE as a network
 * port and you can upload to it wirelessly. Very useful when the board is
 * inside an enclosure, on a wall, or otherwise awkward to reach.
 *
 * OTA can only update a board already running OTA-capable firmware, so this
 * first upload has to go over USB.
 *
 * LED: green = idle and ready     hue sweep = update in progress
 *
 * Libraries: FastLED 3.6.0+ (ArduinoOTA ships with the ESP32 core)
 * NOTE: does not apply to a bare ESP32-P4.
 */

#include <WiFi.h>
#include <ArduinoOTA.h>
#include <FastLED.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define RGB_LED_PIN 48
#define NUM_LEDS    1
CRGB leds[NUM_LEDS];

void led(CRGB c) { leds[0] = c; FastLED.show(); }

void setup() {
  Serial.begin(115200);
  delay(300);

  FastLED.addLeds<WS2812, RGB_LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(40);
  led(CRGB(0, 0, 120));

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi");
  while (WiFi.status() != WL_CONNECTED) { Serial.print('.'); delay(250); }
  Serial.printf(" connected, IP %s\n", WiFi.localIP().toString().c_str());

  // By default the radio dozes between beacons, adding tens to hundreds of
  // milliseconds of latency. ArduinoOTA waits only 1 second for the first
  // chunk and does not retry it, so modem sleep alone can make every OTA
  // fail. A mains-powered device has no reason to sleep.
  WiFi.setSleep(false);

  ArduinoOTA.setHostname("esp32-ota-demo");   // how it appears in Tools > Port
  ArduinoOTA.setTimeout(5000);

  // Without these callbacks a failed update is completely silent: the core's
  // own logging is compiled out at the default debug level.
  ArduinoOTA.onStart([]()   { Serial.println("OTA: starting"); });
  ArduinoOTA.onEnd([]()     { Serial.println("OTA: done, rebooting"); });
  ArduinoOTA.onProgress([](unsigned int done, unsigned int total) {
    uint8_t pct = total ? (done * 100) / total : 0;
    leds[0] = CHSV(pct * 255 / 100, 255, 255);   // red -> green as it goes
    FastLED.show();
    static uint8_t last = 255;
    if (pct / 10 != last) { last = pct / 10; Serial.printf("OTA: %u%%\n", pct); }
  });
  ArduinoOTA.onError([](ota_error_t e) {
    // 0=AUTH 1=BEGIN 2=CONNECT 3=RECEIVE 4=END
    Serial.printf("OTA: ERROR %u\n", (unsigned)e);
    led(CRGB::Red);
  });

  ArduinoOTA.begin();
  Serial.println("OTA ready. Look for \"esp32-ota-demo\" under Tools > Port.");
  led(CRGB::Green);
}

void loop() {
  // Must run often. Anything that blocks the loop for long will stall an
  // upload in progress and fail it.
  ArduinoOTA.handle();
  delay(10);
}
