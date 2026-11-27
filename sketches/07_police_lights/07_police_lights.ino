// 07_police_lights
// Left half flashes red, right half flashes blue, then swap.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int FLASHES = 3;      // flashes per side
const int FLASH_MS = 70;    // how long each flash lasts
const int HALF = NUM_LEDS / 2;

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void flashHalf(int firstLed, uint32_t color) {
  for (int n = 0; n < FLASHES; n++) {
    leds.clear();
    leds.fill(color, firstLed, HALF);
    leds.show();
    delay(FLASH_MS);
    leds.clear();
    leds.show();
    delay(FLASH_MS);
  }
}

void loop() {
  flashHalf(0, leds.Color(255, 0, 0));     // left half red
  flashHalf(HALF, leds.Color(0, 0, 255));  // right half blue
}
