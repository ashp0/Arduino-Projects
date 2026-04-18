// Ashwin Paudel
// Plant health monitor: reads soil moisture + DHT11 humidity/temperature,
// shows readings on an I2C LCD, and auto-waters when soil is too dry.
// Board: Arduino Uno R4
// Components: I2C LCD1602, DHT11, Soil Moisture Sensor, Water Pump + TA6586
// Libraries: LiquidCrystal I2C, DHT sensor library (Adafruit)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHT_PIN          4
#define DHT_TYPE         DHT11
#define SOIL_PIN         A0
#define PUMP_PIN         8
#define DRY_THRESHOLD    580  // values above this = soil too dry

DHT envSensor(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(SOIL_PIN, INPUT);
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  lcd.init();
  lcd.backlight();
  envSensor.begin();
}

void loop() {
  float humidity    = envSensor.readHumidity();
  float temperature = envSensor.readTemperature();
  int   soilLevel   = analogRead(SOIL_PIN);

  // Page 1 — temp & humidity
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: " + String(temperature) + "C");
  lcd.setCursor(0, 1);
  lcd.print("Hum:  " + String(humidity) + "%");
  delay(2000);

  // Page 2 — soil moisture + pump if needed
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Soil moisture:");
  lcd.setCursor(0, 1);
  lcd.print(String(soilLevel));

  if (soilLevel > DRY_THRESHOLD) {
    digitalWrite(PUMP_PIN, HIGH);
    delay(1000);
    digitalWrite(PUMP_PIN, LOW);
  }

  delay(2000);
}
