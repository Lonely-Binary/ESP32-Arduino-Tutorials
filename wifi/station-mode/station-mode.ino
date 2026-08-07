/*
 * WiFi Station Mode — joining a network
 * -------------------------------------
 * Connects to your WiFi and reports progress on the onboard LED:
 *   blue pulse = trying     green = connected     red = failed
 *
 * "Station mode" means the board joins an existing network as a client,
 * the same way a phone does. (The opposite, access-point mode, is where
 * the board *is* the network — that's the provisioning-portal lesson.)
 *
 * Library: FastLED 3.6.0+
 * NOTE: does not apply to a bare ESP32-P4, which has no radio of its own.
 */

#include <WiFi.h>
#include <FastLED.h>

// ---------------------------------------------------------------------------
// EDIT THESE — and never commit real credentials to a public repository.
// ---------------------------------------------------------------------------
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

  WiFi.mode(WIFI_STA);                 // station: join a network, don't be one
  WiFi.begin(WIFI_SSID, WIFI_PASS);    // returns immediately; connecting happens in the background

  Serial.printf("Connecting to \"%s\"", WIFI_SSID);

  // Poll until connected, with a ceiling so a wrong password doesn't hang forever.
  uint32_t deadline = millis() + 20000;
  bool blueOn = false;
  while (WiFi.status() != WL_CONNECTED && millis() < deadline) {
    blueOn = !blueOn;
    led(blueOn ? CRGB(0, 0, 120) : CRGB::Black);   // pulse blue while trying
    Serial.print('.');
    delay(250);
  }

  if (WiFi.status() == WL_CONNECTED) {
    led(CRGB::Green);
    Serial.printf("\nConnected. IP address: %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("Signal strength: %d dBm\n", WiFi.RSSI());
  } else {
    led(CRGB::Red);
    Serial.println("\nCouldn't connect. Check the name, the password, and that");
    Serial.println("the network is 2.4GHz — the ESP32 cannot see 5GHz networks.");
  }
}

void loop() {
  // The WiFi driver reconnects on its own if the router restarts, so all
  // we do here is keep the LED honest about the current state.
  static bool wasConnected = true;
  bool now = (WiFi.status() == WL_CONNECTED);
  if (now != wasConnected) {
    wasConnected = now;
    led(now ? CRGB::Green : CRGB(60, 30, 0));   // amber = dropped, retrying
    Serial.println(now ? "reconnected" : "connection lost, retrying...");
  }
  delay(500);
}
