// 12_button_switcher
// Press the BOOT button (GPIO 0) to switch between three patterns.
// Press it only while the sketch is running: holding BOOT during a reset puts
// the board into upload mode instead.

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;      // the GPIO wired to the strip's DIN
const int NUM_LEDS = 10;
const int BRIGHTNESS = 50;   // 0-255. Keep it low on USB power.
const int BUTTON_PIN = 0;   // the BOOT button is wired to GPIO 0
const int NUM_MODES = 3;

Adafruit_NeoPixel leds(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

int mode = 0;             // which pattern is showing: 0, 1 or 2
bool wasPressed = false;  // was the button down last time we looked?
long rainbowHue = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // reads HIGH normally, LOW while pressed
  leds.begin();
  leds.setBrightness(BRIGHTNESS);
  leds.clear();
  leds.show();
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed && !wasPressed) {     // only at the moment it goes down
    mode = (mode + 1) % NUM_MODES;  // 0, 1, 2, 0, 1, 2 ...
    delay(30);                      // ignore switch bounce
  }
  wasPressed = pressed;

  if (mode == 0) {
    leds.fill(leds.Color(255, 80, 0));  // solid orange
  } else if (mode == 1) {
    for (int i = 0; i < NUM_LEDS; i++) {  // moving rainbow
      long hue = rainbowHue + i * 65536L / NUM_LEDS;
      leds.setPixelColor(i, leds.gamma32(leds.ColorHSV(hue)));
    }
    rainbowHue += 256;
  } else {
    leds.clear();  // halves take turns, red and blue
    if ((millis() / 300) % 2 == 0) {
      leds.fill(leds.Color(255, 0, 0), 0, NUM_LEDS / 2);
    } else {
      leds.fill(leds.Color(0, 0, 255), NUM_LEDS / 2, NUM_LEDS - NUM_LEDS / 2);
    }
  }
  leds.show();
  delay(20);  // short pause so the loop doesn't race (and the button stays responsive)
}
