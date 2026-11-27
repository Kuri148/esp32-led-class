// 03_ten_leds
// Step 3: a string of TEN WS2812B LEDs. Same wiring as step 2, now the whole strip.
// Wire to the DIN end of the strip (the arrows point AWAY from it).
//
// Wiring:
//   Strip 5V  -> ESP32 VIN
//   Strip GND -> ESP32 GND
//   Strip DIN -> 330 ohm resistor -> ESP32 GPIO 5
//
// Power: each LED can draw ~60 mA at full white, so 10 LEDs can pull ~600 mA.
// BRIGHTNESS 50 keeps that well within what a laptop USB port can give.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;
const int NUM_LEDS = 10;   // the only big change from step 2
const int BRIGHTNESS = 50;

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  // Light the LEDs one at a time, like filling a bar
  for (int i = 0; i < NUM_LEDS; i++) {               // i counts 0, 1, 2 ... 9
    leds.setPixelColor(i, leds.Color(0, 150, 255));  // sky blue
    leds.show();
    delay(150);
  }
  delay(500);

  // Then turn them all off and start again
  leds.clear();
  leds.show();
  delay(500);
}
