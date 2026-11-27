// 04_rainbow_chase
// Step 4: one simple pattern. A rainbow spread across the strip that slowly moves.
// Idea: each LED gets a hue a little ahead of its neighbor.
// Every frame, the whole rainbow shifts one small step.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;  // try 20 or 120
const int SPEED_MS = 20;    // smaller = faster
const int STEP = 256;       // how far the rainbow moves each frame (try 1024)

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

long startHue = 0;  // where the rainbow starts. Hue runs 0 to 65535 around the color wheel.

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  for (int i = 0; i < NUM_LEDS; i++) {
    // Spread one full color wheel across all the LEDs
    long hue = startHue + (i * 65536L / NUM_LEDS);
    leds.setPixelColor(i, leds.gamma32(leds.ColorHSV(hue)));
  }
  leds.show();

  startHue += STEP;  // shift the rainbow for next time
  delay(SPEED_MS);
}
