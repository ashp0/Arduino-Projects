// Ashwin Paudel
// Press the button on pin 7 to nudge the mouse cursor 10 px to the right.
// Uncomment the other Mouse.move() calls to change direction.
// Board: Arduino Uno R4

#include <Mouse.h>

const int BTN_PIN = 7;

void setup() {
  pinMode(BTN_PIN, INPUT);
  Mouse.begin();
  delay(1000);
}

void loop() {
  if (digitalRead(BTN_PIN) != HIGH) return;

  Mouse.move(10, 0);   // right
  // Mouse.move(-10, 0); // left
  // Mouse.move(0,  10); // down
  // Mouse.move(0, -10); // up
  delay(200);
}
