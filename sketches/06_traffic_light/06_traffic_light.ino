// 06_traffic_light
// A traffic light: green, then yellow, then red, with real-life timings.
// The strip is split into three lamps: LEDs 0-2 red, 4-5 yellow, 7-9 green.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int GREEN_MS = 5000;
const int YELLOW_MS = 2000;
const int RED_MS = 5000;

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

// Light only one section of the strip, then wait.
void showLamp(int firstLed, int count, uint32_t color, int waitMs) {
  leds.clear();
  leds.fill(color, firstLed, count);  // fill(color, first LED, how many)
  leds.show();
  delay(waitMs);
}

void loop() {
  showLamp(7, 3, leds.Color(0, 255, 0), GREEN_MS);     // green: LEDs 7, 8, 9
  showLamp(4, 2, leds.Color(255, 150, 0), YELLOW_MS);  // yellow: LEDs 4, 5
  showLamp(0, 3, leds.Color(255, 0, 0), RED_MS);       // red: LEDs 0, 1, 2
}
