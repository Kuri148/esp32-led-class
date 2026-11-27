// 13_helper_functions
// A toolbox of handy functions. Copy any of them into your own sketch,
// below setup(), and call them from loop().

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

// Fill the whole strip with one color and show it.
void fillColor(int red, int green, int blue) {
  leds.fill(leds.Color(red, green, blue));
  leds.show();
}

// Light LEDs one at a time, like a wipe.
void colorWipe(uint32_t color, int waitMs) {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds.setPixelColor(i, color);
    leds.show();
    delay(waitMs);
  }
}

// Blink the whole strip a number of times.
void blinkAll(uint32_t color, int times, int waitMs) {
  for (int n = 0; n < times; n++) {
    leds.fill(color);
    leds.show();
    delay(waitMs);
    leds.clear();
    leds.show();
    delay(waitMs);
  }
}

// A color from the color wheel (0-65535), gamma-corrected so it looks right.
uint32_t wheel(long hue) {
  return leds.gamma32(leds.ColorHSV(hue));
}

void loop() {
  colorWipe(leds.Color(0, 255, 120), 80);
  blinkAll(wheel(10000), 3, 150);
  fillColor(255, 0, 255);
  delay(1000);
}
