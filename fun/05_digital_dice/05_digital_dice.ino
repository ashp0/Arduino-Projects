// Ashwin Paudel
// Shake a tilt switch to roll a virtual die — result shown on a
// 7-segment display driven by a 74HC595 shift register.
// Board: Arduino Uno R4 | Component: 7-Segment + 74HC595 + Tilt Switch

const int DATA_PIN  = 10; // DS
const int CLOCK_PIN = 13; // SH_CP
const int LATCH_PIN = 12; // ST_CP
const int TILT_PIN  = 2;

// Common-cathode byte patterns for faces 1-6
const byte FACE_MAP[] = {
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101  // 6
};

volatile bool rolling      = false;
unsigned long shakeTime    = 0;

void showFace(byte face) {
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, face);
  digitalWrite(LATCH_PIN, HIGH);
}

void rollDice() {
  if (digitalRead(TILT_PIN) == LOW) {
    shakeTime = millis();
    rolling   = true;
  }
}

void setup() {
  pinMode(DATA_PIN,  OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(TILT_PIN,  INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(TILT_PIN), rollDice, CHANGE);
}

void loop() {
  if (!rolling) return;

  byte result = random(0, 6);
  showFace(FACE_MAP[result]);
  delay(80);

  if (millis() - shakeTime > 1000) {
    rolling = false;
  }
}
