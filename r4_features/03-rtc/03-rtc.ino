// Ashwin Paudel
// Uses the R4's on-chip RTC to toggle the built-in LED every 2 seconds
// via a periodic interrupt callback. Keeps the main loop clean.
// Board: Arduino Uno R4

#include "RTC.h"

volatile bool tickFlag = false;
bool ledState          = false;
const int LED_PIN      = LED_BUILTIN;

void onTick() {
  tickFlag = true;  // set flag in ISR; do real work in loop()
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  RTC.begin();

  // RTC needs a valid time before setPeriodicCallback works
  RTCTime startTime(1, Month::JANUARY, 2024, 12, 0, 0, DayOfWeek::MONDAY, SaveLight::SAVING_TIME_INACTIVE);
  RTC.setTime(startTime);

  if (!RTC.setPeriodicCallback(onTick, Period::ONCE_EVERY_2_SEC)) {
    Serial.println("ERROR: could not set RTC periodic callback.");
  }
}

void loop() {
  if (!tickFlag) return;

  ledState = !ledState;
  digitalWrite(LED_PIN, ledState);
  Serial.println(ledState ? "LED ON (RTC tick)" : "LED OFF (RTC tick)");
  tickFlag = false;
}
