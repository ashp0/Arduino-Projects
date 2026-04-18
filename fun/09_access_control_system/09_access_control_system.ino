// Ashwin Paudel
// RFID door lock: scans a card UID and compares it against a stored
// authorised ID. Match = stepper motor opens the door + success beep.
// No match = long failure beep.
// Board: Arduino Uno R4 | Components: MFRC522, 28BYJ-48 Stepper, Buzzer

#include <rfid1.h>
#include <Stepper.h>
#include <Wire.h>

#define ID_LEN 4

const int STEPS_PER_REV = 2048;
const int MOTOR_RPM     = 16;
const int IN1 = 11, IN2 = 10, IN3 = 9, IN4 = 8;
const int BUZ_PIN = 12;

// Change this to match your authorised card UID
const uchar AUTH_ID[ID_LEN] = { 0x36, 0xE2, 0xC4, 0xF7 };

uchar scannedUID[ID_LEN] = { 0 };
bool  unlocked = false;

RFID1  rfid;
Stepper door(STEPS_PER_REV, IN1, IN3, IN2, IN4);

void beep(int durationMs, int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZ_PIN, HIGH); delay(durationMs);
    digitalWrite(BUZ_PIN, LOW);  delay(100);
  }
}

bool scanCard() {
  uchar status, buf[MAX_LEN];
  status = rfid.request(PICC_REQIDL, buf);
  if (status != MI_OK) return false;

  status = rfid.anticoll(buf);
  if (status != MI_OK) return false;

  Serial.print("Scanned UID: ");
  for (int i = 0; i < ID_LEN; i++) {
    scannedUID[i] = buf[i];
    Serial.print("0x"); Serial.print(buf[i], HEX); Serial.print(" ");
  }
  Serial.println();

  delay(500);
  rfid.halt();
  beep(150, 1);
  return true;
}

bool verifyUID() {
  for (int i = 0; i < ID_LEN; i++) {
    if (scannedUID[i] != AUTH_ID[i]) {
      beep(500, 1);  // fail tone
      return false;
    }
  }
  beep(100, 3); // success tone
  return true;
}

void openDoor() {
  door.step(512);   // quarter turn open (~90°)
  delay(5000);      // hold open
  door.step(-512);  // close again
}

void setup() {
  Serial.begin(9600);
  door.setSpeed(MOTOR_RPM);
  pinMode(BUZ_PIN, OUTPUT);
  rfid.begin(7, 5, 4, 3, 6, 2);
  rfid.init();
  Serial.println("Access control ready. Present card.");
}

void loop() {
  if (!unlocked) {
    if (scanCard()) unlocked = verifyUID();
    memset(scannedUID, 0, ID_LEN);
  }
  if (unlocked) {
    openDoor();
    unlocked = false;
  }
}
