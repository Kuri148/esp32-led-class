// 02b_color_mixer
// Making colors: show a list of mixed colors on ONE WS2812B LED.
// Same wiring as 02_one_rgb_led (DIN -> 330 ohm -> GPIO 5).

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 1;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int HOLD_MS = 1500;   // how long each color stays on

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void showColor(int red, int green, int blue) {
  leds.setPixelColor(0, leds.Color(red, green, blue));
  leds.show();
  delay(HOLD_MS);
}

void loop() {
  showColor(255, 255, 0);   // yellow  = red + green
  showColor(0, 255, 255);   // cyan    = green + blue
  showColor(255, 0, 255);   // magenta = red + blue
  showColor(255, 120, 0);   // orange  = lots of red, some green
  showColor(128, 0, 255);   // purple
  showColor(255, 60, 120);  // pink
  showColor(255, 180, 80);  // warm white
  showColor(0, 0, 0);       // off
  // Add your own: showColor(?, ?, ?);
}
