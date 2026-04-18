// Ashwin Paudel
// Hands-free trash can: HC-SR04 measures average distance over 3 readings.
// Lid opens (servo) if something is within 20 cm.
// Board: Arduino Uno R4 | Component: SG90 Servo + HC-SR04

#include <Servo.h>

Servo lid;
const int SERVO_PIN = 9;
const int OPEN_POS  = 0;
const int SHUT_POS  = 90;

const int TRIG_PIN  = 5;
const int ECHO_PIN  = 6;
const int THRESHOLD = 20; // cm

float pingDistance() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH) / 58.0f;
}

float averageDistance() {
  float total = 0;
  for (int i = 0; i < 3; i++) {
    total += pingDistance();
    delay(10);
  }
  return total / 3.0f;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lid.attach(SERVO_PIN);
  lid.write(SHUT_POS);
  delay(100);
  lid.detach();
}

void loop() {
  float dist = averageDistance();
  Serial.println(dist);

  if (dist <= THRESHOLD) {
    lid.attach(SERVO_PIN);
    delay(1);
    lid.write(OPEN_POS);
    delay(3500);
  } else {
    lid.write(SHUT_POS);
    delay(1000);
    lid.detach();
  }
}
