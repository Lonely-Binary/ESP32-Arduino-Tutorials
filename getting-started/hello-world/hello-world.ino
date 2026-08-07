/*
 * Hello World — your first ESP32 sketch
 * -------------------------------------
 * Proves three things at once: the toolchain can build, the board accepts
 * an upload, and Serial output actually reaches you.
 *
 * No libraries needed. rgbLedWrite() ships with the ESP32 Arduino core.
 *
 * Board: ESP32S3 Dev Module  (Tools -> Board)
 * IMPORTANT: also set Tools -> USB CDC On Boot -> Enabled, or the Serial
 * Monitor stays blank on this board. See the README.
 */

// The only board-specific line in this sketch.
// Lonely Binary ESP32-S3 = 48. Other boards: see ../../boards/
#define RGB_LED_PIN 48

void setup() {
  Serial.begin(115200);
  delay(300);                 // give the USB serial link a moment to come up
  Serial.println("Hello from the ESP32-S3!");
}

void loop() {
  // rgbLedWrite(pin, red, green, blue) — each 0-255.
  // Deliberately dim: this LED is uncomfortably bright at full power.
  rgbLedWrite(RGB_LED_PIN, 40, 0, 0);   // red
  delay(500);
  rgbLedWrite(RGB_LED_PIN, 0, 40, 0);   // green
  delay(500);
  rgbLedWrite(RGB_LED_PIN, 0, 0, 40);   // blue
  delay(500);

  Serial.println("...still running");
}
