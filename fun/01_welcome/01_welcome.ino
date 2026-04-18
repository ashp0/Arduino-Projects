// Ashwin Paudel
// Plays a welcome melody through a DAC-connected speaker whenever
// the PIR sensor detects someone walking by.
// Board: Arduino Uno R4 | Component: PIR Sensor + Audio Module + Speaker

#include "analogWave.h"
#include "pitches.h"

#define PIR_PIN 8

analogWave wave(DAC);

// Each pair: [note, duration_divisor]  (4 = quarter, etc.)
int melody[] = {
  NOTE_C4, 4,  NOTE_E4, 4,  NOTE_G4, 4,
  NOTE_C5, 4,  NOTE_G4, 4,  NOTE_E4, 4,  NOTE_C4, 4
};

const int BPM          = 60;
const float BEAT_MS    = 60000.0f / BPM;
int noteIdx            = 0;

void playMelody() {
  noteIdx = 0;
  int totalNotes = sizeof(melody) / sizeof(melody[0]);

  while (noteIdx < totalNotes) {
    int divisor  = melody[noteIdx + 1];
    int duration = (int)(BEAT_MS / abs(divisor));
    if (divisor < 0) duration = (int)(duration * 1.5f); // dotted note

    wave.freq(melody[noteIdx]);
    delay((int)(duration * 0.85f));
    wave.stop();
    delay((int)(duration * 0.15f));

    noteIdx += 2;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  wave.sine(10);
}

void loop() {
  if (digitalRead(PIR_PIN) == HIGH) {
    playMelody();
    delay(5000); // cooldown before listening again
  }
}
