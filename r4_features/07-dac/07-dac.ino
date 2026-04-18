// Ashwin Paudel
// Plays the Super Mario Bros. theme through the R4's DAC using
// the analogWave library. Each note is 85% sound, 15% silence
// to keep the rhythm crisp.
// Board: Arduino Uno R4 | Component: Audio Module + Speaker

#include "analogWave.h"
#include "pitches.h"

analogWave wave(DAC);

// Score: note + duration pairs  (negative = dotted note)
int melody[] = {
  NOTE_E5,8, NOTE_E5,8, REST,8, NOTE_E5,8, REST,8, NOTE_C5,8, NOTE_E5,8,
  NOTE_G5,4, REST,4, NOTE_G4,8, REST,4,
  NOTE_C5,-4, NOTE_G4,8, REST,4, NOTE_E4,-4,
  NOTE_A4,4, NOTE_B4,4, NOTE_AS4,8, NOTE_A4,4,
  NOTE_G4,-8, NOTE_E5,-8, NOTE_G5,-8, NOTE_A5,4, NOTE_F5,8, NOTE_G5,8,
  REST,8, NOTE_E5,4, NOTE_C5,8, NOTE_D5,8, NOTE_B4,-4,
};

const int BPM       = 200;
const int WHOLE_MS  = (60000 * 4) / BPM;
int noteIdx = 0;

void setup() {
  wave.sine(10);
}

void loop() {
  int divisor = melody[noteIdx + 1];
  int dur     = (divisor > 0) ? WHOLE_MS / divisor : (int)(WHOLE_MS / abs(divisor) * 1.5f);

  wave.freq(melody[noteIdx]);
  delay((int)(dur * 0.85f));
  wave.stop();
  delay((int)(dur * 0.15f));

  noteIdx += 2;
  int total = sizeof(melody) / sizeof(melody[0]);
  noteIdx %= total;

  if (noteIdx == 0) delay(1000); // pause between repetitions
}
