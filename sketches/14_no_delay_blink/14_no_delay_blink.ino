// 14_no_delay_blink
// Blink the strip WITHOUT delay(), using millis(). Nothing waits,
// so the rest of loop() keeps running (good for reading buttons).

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const unsigned long INTERVAL_MS = 500;

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

unsigned long lastChange = 0;  // when we last switched, in milliseconds since power-on
bool isOn = false;

void setup() {
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  if (millis() - lastChange >= INTERVAL_MS) {  // has enough time passed?
    lastChange = millis();
    isOn = !isOn;                              // flip on <-> off
    if (isOn) {
      leds.fill(leds.Color(0, 255, 0));
    } else {
      leds.clear();
    }
    leds.show();
  }
  // Other code here keeps running. Nothing above makes it wait.
}
