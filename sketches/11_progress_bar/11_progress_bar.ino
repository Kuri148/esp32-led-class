// 11_progress_bar
// A bar that fills the strip over 10 seconds, red to green, then flashes when done.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const unsigned long DURATION_MS = 10000;  // how long the bar takes to fill

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  leds.clear();
  for (int i = 0; i < NUM_LEDS; i++) {
    long hue = (long)i * 21845 / (NUM_LEDS - 1);  // red (0) at the start to green (21845) at the end
    leds.setPixelColor(i, leds.gamma32(leds.ColorHSV(hue)));
    leds.show();
    delay(DURATION_MS / NUM_LEDS);
  }

  // Done: flash green three times
  for (int n = 0; n < 3; n++) {
    leds.fill(leds.Color(0, 255, 0));
    leds.show();
    delay(200);
    leds.clear();
    leds.show();
    delay(200);
  }
  delay(1000);
}
