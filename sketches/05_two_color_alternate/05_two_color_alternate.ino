// 05_two_color_alternate
// Every other LED a different color, then swap them.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int SWAP_MS = 500;    // time between swaps

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

uint32_t colorA = Adafruit_NeoPixel::Color(255, 0, 0);  // red
uint32_t colorB = Adafruit_NeoPixel::Color(0, 0, 255);  // blue

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void showAlternate(uint32_t evenColor, uint32_t oddColor) {
  for (int i = 0; i < NUM_LEDS; i++) {
    if (i % 2 == 0) {  // % is the remainder: i % 2 is 0 for even numbers
      leds.setPixelColor(i, evenColor);
    } else {
      leds.setPixelColor(i, oddColor);
    }
  }
  leds.show();
}

void loop() {
  showAlternate(colorA, colorB);
  delay(SWAP_MS);
  showAlternate(colorB, colorA);
  delay(SWAP_MS);
}
