// Ashwin Paudel
// Touch any of the 12 MPR121 channels to play a musical note through
// the DAC. Great for fruit piano experiments!
// Board: Arduino Uno R4 | Component: MPR121 + Audio Module + Speaker
// Library: Adafruit MPR121

#include <Wire.h>
#include "Adafruit_MPR121.h"
#include "analogWave.h"
#include "pitches.h"

Adafruit_MPR121 touchPad = Adafruit_MPR121();
analogWave wave(DAC);

const int PAD_NOTES[12] = {
  NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4,
  NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5,
  NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5
};

void playNote(int freq) {
  wave.freq(freq);
  delay(300);
  wave.stop();
}

void setup() {
  Serial.begin(9600);
  while (!Serial);

  if (!touchPad.begin(0x5A)) {
    Serial.println("MPR121 not found!");
    while (1);
  }
  Serial.println("Fruit piano ready — touch a pad!");
  wave.sine(10);
}

void loop() {
  uint16_t touched = touchPad.touched();

  for (int i = 0; i < 12; i++) {
    if (touched & (1 << i)) {
      playNote(PAD_NOTES[i]);
    }
  }
  delay(10);
}
