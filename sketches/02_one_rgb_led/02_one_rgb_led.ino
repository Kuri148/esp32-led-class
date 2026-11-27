// 02_one_rgb_led
// Step 2: light ONE WS2812B addressable RGB LED and cycle red, green, blue, white.
// Needs the "Adafruit NeoPixel" library (Sketch > Include Library > Manage Libraries).
//
// Wiring:
//   LED 5V  -> ESP32 VIN (5V from USB)
//   LED GND -> ESP32 GND
//   LED DIN -> 330 ohm resistor -> ESP32 GPIO 5 (labelled D5)

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;     // the GPIO wired to DIN
const int NUM_LEDS = 1;     // just one LED for now
const int BRIGHTNESS = 50;  // 0-255. Keep it low on USB power.

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);
// Colors look swapped (red shows green)? Change NEO_GRB to NEO_RGB.

void setup() {
  leds.begin();                    // get the LED ready
  leds.setBrightness(BRIGHTNESS);
  leds.clear();                    // start with it off
  leds.show();
}

void showColor(int red, int green, int blue) {
  leds.setPixelColor(0, leds.Color(red, green, blue));  // LED number 0 is the first one
  leds.show();                                          // nothing changes until show()
}

void loop() {
  showColor(255, 0, 0);      // red
  delay(1000);
  showColor(0, 255, 0);      // green
  delay(1000);
  showColor(0, 0, 255);      // blue
  delay(1000);
  showColor(255, 255, 255);  // white = all three
  delay(1000);
  // Try: (255, 255, 0) yellow, (255, 0, 255) magenta, (0, 255, 255) cyan
}
