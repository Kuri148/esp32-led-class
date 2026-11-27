// 09_breathing
// Fade the whole strip up and down smoothly, like slow breathing.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const long HUE = 50000;     // color on the wheel (0-65535). 50000 is purple.
const int STEP = 3;         // brightness change per frame
const int SPEED_MS = 15;    // smaller = faster breathing

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void showLevel(int level) {
  // gamma32 makes the fade look even to your eye
  leds.fill(leds.gamma32(leds.ColorHSV(HUE, 255, level)));
  leds.show();
  delay(SPEED_MS);
}

void loop() {
  for (int level = 0; level <= 255; level += STEP) {  // breathe in
    showLevel(level);
  }
  for (int level = 255; level >= 0; level -= STEP) {  // breathe out
    showLevel(level);
  }
  delay(300);  // short pause at the bottom
}
