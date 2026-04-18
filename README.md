# Arduino Elite Explorer Kit — Personal Project Collection

**Author:** Ashwin Paudel  
**Board:** Arduino Uno R4 (WiFi & standard)

A collection of Arduino sketches I wrote while working through the Elite Explorer Kit. Covers sensors, actuators, displays, audio, games, and IoT connectivity.

---

## Basic Projects

| # | Sketch | Component |
|---|--------|-----------|
| 01 | Photoresistor | Light sensor → Serial |
| 02 | Thermistor | Temperature (Steinhart-Hart) |
| 03 | Soil Moisture | Analog moisture sensor |
| 04 | Tilt Switch | Digital tilt detection |
| 05 | PIR Motion Sensor | Passive infrared motion |
| 06 | Ultrasonic + LCD | HC-SR04 distance on I2C LCD |
| 07 | DHT11 Humidity/Temp | Heat index calculation |
| 08 | MFRC522 RFID | Card type + UID reader |
| 09 | GY-87 IMU (full) | MPU6050 + QMC5883L + BMP180 |
| 09b | BMP180 only | Barometer / altitude |
| 09c | Compass calibration | QMC5883L calibration tool |
| 09d | MPU6050 only | Accel + gyro + temp |
| 09e | QMC5883L only | Magnetometer + compass heading |
| 10 | LED Blink | 500ms blink |
| 11 | RGB LED | Colour cycling via PWM |
| 12 | WS2812 NeoPixels | Blue pixel chase (FastLED) |
| 13 | 7-Segment Display | 1-9, A-F sequence |
| 14 | I2C LCD | Static text display |
| 15 | OLED SSD1306 | Full demo: text, scroll, bitmap |
| 16a | Active Buzzer | 1Hz on/off tone |
| 16b | Passive Buzzer | Melody via tone() |
| 17 | Speaker | Melody via audio module |
| 18 | Button + LED | Button holds LED on |
| 19 | Potentiometer | PWM LED brightness control |
| 20 | Joystick | X/Y/Z axes to Serial |
| 21 | Keypad | 4×4 key press/release events |
| 22 | IR Receiver | Remote control decoder |
| 23 | MPR121 | 12-pad capacitive touch |
| 24 | DC Motor | CW/CCW via Serial command |
| 25 | Water Pump | 5-second pump run |
| 26 | Stepper Motor | 28BYJ-48 CW + CCW |
| 27 | Servo | 0°–180° sweep (SG90) |
| 28 | Relay | Toggle relay every 1s |
| 29 | 74HC595 | Shift register 7-segment |

## Fun Projects

| # | Sketch | Description |
|---|--------|-------------|
| 01 | Welcome Melody | PIR-triggered DAC melody |
| 02 | Fruit Piano | MPR121 touch → musical notes |
| 03 | HueDial | Potentiometer colour wheel |
| 04 | Light Bar | Photoresistor → LED bar graph |
| 05 | Digital Dice | Tilt to roll, 7-segment result |
| 06 | Smart Fan | Temp-controlled fan + manual override |
| 07 | Smart Trash Can | HC-SR04 auto-lid servo |
| 08 | Plant Monitor | Soil moisture + DHT11 + auto-pump |
| 09 | Access Control | RFID door lock + stepper motor |
| 10 | Guess the Number | IR remote number game on LCD |
| 11 | Escape Square | IMU-controlled LED matrix game |
| 12 | Pong | OLED Pong with buttons |
| 13 | Snake | Joystick Snake on LED matrix |

## IoT Projects

| # | Sketch | Description |
|---|--------|-------------|
| 01 | Simple Web Server | LED toggle via browser |
| 03 | IFTTT PIR Alert | Motion → IFTTT webhook |
| 04 | MQTT Button | Button press → MQTT publish |
| 05 | CheerLights | MQTT colour → NeoPixel strip |
| 06 | Weather OLED | OpenWeatherMap + NTP on OLED |
| 07 | LightBlue LCD | BLE text → I2C LCD |
| 08 | BLE Env Monitor | DHT11 over BLE Environmental Sensing |

## R4 New Features

| # | Sketch | Description |
|---|--------|-------------|
| 01a | WiFi Access Point | Host your own AP + web server |
| 01b | WiFi Connect | Connect to WPA2 + print info |
| 02 | Bluetooth BLE | BLE LED on/off control |
| 03 | RTC | Periodic 2s LED toggle via RTC ISR |
| 04 | LED Matrix | Animated sequence on built-in matrix |
| 05a | HID Keyboard | Copy/paste shortcut buttons |
| 05b | HID Mouse | Button-controlled cursor movement |
| 06 | ADC Resolution | 8/10/12/14-bit comparison |
| 07 | DAC Audio | Super Mario theme via DAC sine wave |

---

## Libraries Used

- Adafruit MPU6050, BMP085, SSD1306, GFX, MPR121, Keypad, DHT
- QMC5883LCompass by MPrograms
- FastLED by Daniel Garcia
- LiquidCrystal I2C by Frank de Brabander
- IRremote by shirriff / z3t0 / ArminJo
- ArduinoMqttClient, ArduinoBLE by Arduino
- ArduinoJson by Benoit Blanchon
- NTPClient by Fabrice Weinberg
