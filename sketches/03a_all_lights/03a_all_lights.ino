// 03a_all_lights
// Light ALL ten LEDs at once with fill(), then pick out single LEDs by number.
// Wiring: strip 5V -> VIN, GND -> GND, DIN -> 330 ohm -> GPIO 5.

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

void loop() {
  leds.fill(leds.Color(255, 0, 0));  // every LED red
  leds.show();
  delay(1000);

  leds.fill(leds.Color(0, 255, 0));  // every LED green
  leds.show();
  delay(1000);

  leds.fill(leds.Color(0, 0, 255));  // every LED blue
  leds.show();
  delay(1000);

  leds.clear();                                                  // all off
  leds.setPixelColor(0, leds.Color(255, 255, 255));              // the first LED is number 0
  leds.setPixelColor(NUM_LEDS - 1, leds.Color(255, 255, 255));   // the last LED is number 9
  leds.show();
  delay(1000);
}
