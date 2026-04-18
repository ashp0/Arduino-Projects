// Ashwin Paudel
// Temperature-controlled fan with a manual override button.
// Auto mode: fan speed ramps up above 25°C.
// Manual mode: fan runs at full speed regardless.
// LEDs indicate the active mode.
// Board: Arduino Uno R4 | Component: LED, Button, Thermistor, DC Motor

#define MOTOR_PIN   9
#define THERM_PIN   A0
#define BTN_PIN     2
#define LED_AUTO    3
#define LED_MANUAL  4

#define TEMP_THRESHOLD 25.0f  // °C — fan activates above this

bool manualMode = false;

float readTemperature() {
  const float REF_RES   = 10000.0f;
  const float BETA      = 3950.0f;
  const float NOM_TEMP  = 25.0f;
  const float NOM_RES   = 10000.0f;

  float voltage = analogRead(THERM_PIN) * 5.0f / 1023.0f;
  float Rt      = REF_RES * (5.0f - voltage) / voltage;
  float tempK   = 1.0f / ((logf(Rt / NOM_RES) / BETA) + (1.0f / (NOM_TEMP + 273.15f)));
  float tempC   = tempK - 273.15f;

  Serial.print("Temp: "); Serial.print(tempC); Serial.println(" °C");
  return tempC;
}

void setup() {
  Serial.begin(9600);
  pinMode(MOTOR_PIN,  OUTPUT);
  pinMode(THERM_PIN,  INPUT);
  pinMode(BTN_PIN,    INPUT_PULLUP);
  pinMode(LED_AUTO,   OUTPUT);
  pinMode(LED_MANUAL, OUTPUT);

  digitalWrite(LED_AUTO,   HIGH); // start in auto mode
  digitalWrite(LED_MANUAL, LOW);
}

void loop() {
  static bool lastBtn = HIGH;
  bool curBtn = digitalRead(BTN_PIN);

  if (curBtn == LOW && lastBtn == HIGH) {
    manualMode = !manualMode;
    digitalWrite(LED_AUTO,   manualMode ? LOW  : HIGH);
    digitalWrite(LED_MANUAL, manualMode ? HIGH : LOW);
    delay(200);
  }
  lastBtn = curBtn;

  if (manualMode) {
    analogWrite(MOTOR_PIN, 255);
  } else {
    float temp = readTemperature();
    if (temp > TEMP_THRESHOLD) {
      analogWrite(MOTOR_PIN, map((int)temp, (int)TEMP_THRESHOLD, 40, 100, 255));
    } else {
      analogWrite(MOTOR_PIN, 0);
    }
  }
}
