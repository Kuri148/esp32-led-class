// 01_onboard_blink
// Step 1: blink the ESP32 DevKit's built-in blue LED.
// Board: Tools > Board > esp32 > ESP32 Dev Module
// Most DevKit V1 boards wire their user LED to GPIO 2.
// No light? Your board may not have one. Use 02_one_rgb_led instead.

const int LED_PIN = 2;    // the onboard LED's pin
const int WAIT_MS = 500;  // try 100 for fast, 1000 for slow

void setup() {
  // setup() runs ONCE when the board powers on or resets
  pinMode(LED_PIN, OUTPUT);  // this pin will send power out
}

void loop() {
  // loop() runs over and over, forever
  digitalWrite(LED_PIN, HIGH);  // LED on
  delay(WAIT_MS);               // wait (milliseconds)
  digitalWrite(LED_PIN, LOW);   // LED off
  delay(WAIT_MS);
}
