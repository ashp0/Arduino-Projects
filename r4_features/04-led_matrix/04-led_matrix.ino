// Ashwin Paudel
// Loads and loops an animation sequence on the R4's built-in LED matrix.
// Frames are defined in animation.h.
// Board: Arduino Uno R4 WiFi

#include "Arduino_LED_Matrix.h"
#include "animation.h"

ArduinoLEDMatrix matrix;

void setup() {
  matrix.loadSequence(animation);
  matrix.begin();
  matrix.play(true); // loop forever
}

void loop() {
  // Animation runs autonomously — nothing needed here
}
