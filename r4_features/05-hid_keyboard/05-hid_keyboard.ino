// Ashwin Paudel
// Two-button copy/paste shortcut pad using the R4's USB HID keyboard.
// Pin 7 → Ctrl+C,  Pin 6 → Ctrl+V.
// Board: Arduino Uno R4

#include <Keyboard.h>

const int COPY_BTN  = 7;
const int PASTE_BTN = 6;

void setup() {
  Keyboard.begin();
  pinMode(COPY_BTN,  INPUT);
  pinMode(PASTE_BTN, INPUT);
  delay(1000); // let USB enumerate before sending keystrokes
}

void loop() {
  if (digitalRead(COPY_BTN) == HIGH) {
    Keyboard.press(KEY_LEFT_CTRL);
    Keyboard.press('c');
    Keyboard.releaseAll();
    delay(200);
  } else if (digitalRead(PASTE_BTN) == HIGH) {
    Keyboard.press(KEY_LEFT_CTRL);
    Keyboard.press('v');
    Keyboard.releaseAll();
    delay(200);
  }
}
