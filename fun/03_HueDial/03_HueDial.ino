// Ashwin Paudel
// Rotary hue picker: turn a potentiometer to cycle through the full
// colour wheel on an RGB LED.
// Board: Arduino Uno R4 | Component: RGB LED + Potentiometer

const int RED_PIN   = 12;
const int GREEN_PIN = 10;
const int BLUE_PIN  = 9;
const int KNOB_PIN  = A0;

// Convert hue (0-360) to RGB, writing directly to the LED pins
void applyHue(int hue) {
  float h = hue / 60.0f;
  float c = 1.0f;
  float x = c * (1.0f - fabsf(fmodf(h, 2.0f) - 1.0f));
  float r = 0, g = 0, b = 0;

  if      (h < 1) { r = c; g = x; }
  else if (h < 2) { r = x; g = c; }
  else if (h < 3) { g = c; b = x; }
  else if (h < 4) { g = x; b = c; }
  else if (h < 5) { r = x; b = c; }
  else            { r = c; b = x; }

  analogWrite(RED_PIN,   (int)(r * 255));
  analogWrite(GREEN_PIN, (int)(g * 255));
  analogWrite(BLUE_PIN,  (int)(b * 255));
}

void setup() {
  pinMode(RED_PIN,   OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN,  OUTPUT);
}

void loop() {
  int knob = analogRead(KNOB_PIN);
  int hue  = map(knob, 0, 1023, 0, 359);
  applyHue(hue);
}
