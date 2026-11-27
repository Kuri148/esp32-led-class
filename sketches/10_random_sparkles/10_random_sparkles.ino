// 10_random_sparkles
// Random LEDs flash a random color, then fade away.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int SPARKLE_CHANCE = 30;  // percent chance of a new sparkle each frame
const int FADE = 85;            // percent of brightness kept each frame (higher = longer trails)
const int SPEED_MS = 30;

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

uint8_t level[NUM_LEDS];  // brightness of each LED, 0-255
uint16_t hue[NUM_LEDS];   // color of each LED, 0-65535

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  // Sometimes, start a new sparkle on a random LED
  if (random(100) < SPARKLE_CHANCE) {
    int i = random(NUM_LEDS);  // 0 to NUM_LEDS - 1
    hue[i] = random(65536);    // any color
    level[i] = 255;            // full brightness
  }

  // Draw every LED, then fade it a little for next time
  for (int i = 0; i < NUM_LEDS; i++) {
    leds.setPixelColor(i, leds.gamma32(leds.ColorHSV(hue[i], 255, level[i])));
    level[i] = level[i] * FADE / 100;
  }
  leds.show();
  delay(SPEED_MS);
}
