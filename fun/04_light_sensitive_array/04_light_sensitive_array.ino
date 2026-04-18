// Ashwin Paudel
// Light-level bar graph: brighter room = more LEDs lit.
// Uses a photoresistor to drive 8 LEDs as a VU-meter-style display.
// Board: Arduino Uno R4 | Component: Photoresistor + 8x LEDs

const int NUM_LEDS     = 8;
const int LED_PINS[]   = { 5, 6, 7, 8, 9, 10, 11, 12 };
const int PHOTO_PIN    = A0;

void setup() {
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }
}

void loop() {
  int lightLevel = analogRead(PHOTO_PIN);
  int barsLit    = map(lightLevel, 300, 1023, 0, NUM_LEDS);

  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], i < barsLit ? HIGH : LOW);
  }
}
