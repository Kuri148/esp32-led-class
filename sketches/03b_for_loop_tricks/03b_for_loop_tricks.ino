// 03b_for_loop_tricks
// Three ways to count with a for loop: up, down, and by twos.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  // 1. Count up: light LED 0, then 1, then 2 ... up to 9
  for (int i = 0; i < NUM_LEDS; i++) {
    leds.setPixelColor(i, leds.Color(0, 150, 255));
    leds.show();
    delay(100);
  }

  // 2. Count down: turn them off from LED 9 back to LED 0
  for (int i = NUM_LEDS - 1; i >= 0; i--) {
    leds.setPixelColor(i, 0);  // color 0 = off
    leds.show();
    delay(100);
  }

  // 3. Count by twos: light every other LED (0, 2, 4, 6, 8)
  for (int i = 0; i < NUM_LEDS; i += 2) {
    leds.setPixelColor(i, leds.Color(255, 80, 0));
    leds.show();
    delay(200);
  }
  delay(800);
  leds.clear();
  leds.show();
  delay(400);
}
