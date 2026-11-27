// 02c_hue_wheel
// Making colors with HSV: walk ONE LED all the way around the color wheel.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 1;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int STEP = 256;       // how far to move around the wheel each time
const int SPEED_MS = 10;    // smaller = faster

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

long hue = 0;  // 0 = red, 21845 = green, 43690 = blue, 65536 = back to red

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  // ColorHSV(hue, saturation, value): saturation and value go 0-255
  leds.setPixelColor(0, leds.gamma32(leds.ColorHSV(hue, 255, 255)));
  leds.show();

  hue += STEP;
  if (hue >= 65536) {
    hue = 0;  // all the way round: start again at red
  }
  delay(SPEED_MS);
}
