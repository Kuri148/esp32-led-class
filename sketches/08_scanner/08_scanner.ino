// 08_scanner
// A bright dot with a fading tail that bounces from end to end.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int SPEED_MS = 60;    // smaller = faster

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

int pos = 0;        // which LED the dot is on
int direction = 1;  // +1 moves toward the end, -1 moves back

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

// Set one LED, but only if that LED number exists on the strip.
void setIfOnStrip(int i, uint32_t color) {
  if (i >= 0 && i < NUM_LEDS) {
    leds.setPixelColor(i, color);
  }
}

void loop() {
  leds.clear();
  leds.setPixelColor(pos, leds.Color(255, 0, 0));          // the bright dot
  setIfOnStrip(pos - direction, leds.Color(80, 0, 0));     // tail, one behind
  setIfOnStrip(pos - 2 * direction, leds.Color(20, 0, 0)); // tail, two behind
  leds.show();

  pos += direction;
  if (pos == 0 || pos == NUM_LEDS - 1) {
    direction = -direction;  // hit an end: turn around
  }
  delay(SPEED_MS);
}
