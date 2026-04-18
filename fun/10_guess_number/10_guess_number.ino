// Ashwin Paudel
// Number guessing game: the board picks a secret number (0-99),
// and the player guesses using an IR remote. LCD shows hi/lo hints.
// Board: Arduino Uno R4 | Components: I2C LCD1602, IR Receiver
// Libraries: LiquidCrystal I2C, IRremote

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <IRremote.h>

const int IR_PIN = 5;

LiquidCrystal_I2C lcd(0x27, 16, 2);

int secretNum    = 0;
int currentGuess = 0;
int lowerBound   = 0;
int upperBound   = 99;
String lastIR    = "";

String irCodeToLabel(long code) {
  switch (code) {
    case 0x16: return "0"; case 0x0C: return "1"; case 0x18: return "2";
    case 0x5E: return "3"; case 0x08: return "4"; case 0x1C: return "5";
    case 0x5A: return "6"; case 0x42: return "7"; case 0x52: return "8";
    case 0x4A: return "9"; case 0x19: return "CYCLE"; case 0x45: return "POWER";
    default: return "ERROR";
  }
}

void newRound() {
  randomSeed(analogRead(A0));
  secretNum    = random(99);
  currentGuess = 0;
  lowerBound   = 0;
  upperBound   = 99;

  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("    Welcome!");
  lcd.setCursor(0, 1); lcd.print("  Guess 0-99!");

  Serial.print("Secret: "); Serial.println(secretNum);
}

bool checkGuess() {
  if (currentGuess > secretNum && currentGuess < upperBound) upperBound = currentGuess;
  else if (currentGuess < secretNum && currentGuess > lowerBound) lowerBound = currentGuess;
  else if (currentGuess == secretNum) { currentGuess = 0; return true; }

  currentGuess = 0;
  return false;
}

void updateDisplay(bool correct) {
  lcd.clear();
  if (correct) {
    lcd.setCursor(0, 0); lcd.print("Correct! It's "); lcd.print(secretNum);
    lcd.setCursor(0, 1); lcd.print("   Well done!");
    delay(5000);
    newRound();
    return;
  }
  lcd.setCursor(0, 0); lcd.print("Guess: "); lcd.print(currentGuess);
  lcd.setCursor(0, 1); lcd.print(lowerBound); lcd.print(" < ? < "); lcd.print(upperBound);
}

void setup() {
  Serial.begin(9600);
  lcd.init(); lcd.backlight();
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  newRound();
}

void loop() {
  if (!IrReceiver.decode()) return;

  String key = irCodeToLabel(IrReceiver.decodedIRData.command);

  if (key != "ERROR" && key != lastIR) {
    lastIR = key;

    if (key == "POWER") {
      newRound();
    } else if (key == "CYCLE") {
      updateDisplay(checkGuess());
    } else if (key >= "0" && key <= "9") {
      currentGuess = currentGuess * 10 + key.toInt();
      if (currentGuess >= 10) updateDisplay(checkGuess());
      else updateDisplay(false);
    }
  }
  IrReceiver.resume();
}
