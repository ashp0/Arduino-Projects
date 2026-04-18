// Ashwin Paudel
// BLE LED controller: a central device can write 0 (off) or any
// non-zero value (on) to the switch characteristic to toggle the
// built-in LED.
// Board: Arduino Uno R4 WiFi

#include <ArduinoBLE.h>

BLEService ledService("19B10000-E8F2-537E-4F6C-D104768A1214");
BLEByteCharacteristic ledSwitch("19B10001-E8F2-537E-4F6C-D104768A1214", BLERead | BLEWrite);

const int LED_PIN = LED_BUILTIN;

void setup() {
  Serial.begin(9600);
  while (!Serial);

  pinMode(LED_PIN, OUTPUT);

  if (!BLE.begin()) {
    Serial.println("BLE init failed!"); while (1);
  }

  BLE.setLocalName("UNO R4 LED");
  BLE.setAdvertisedService(ledService);
  ledService.addCharacteristic(ledSwitch);
  BLE.addService(ledService);
  ledSwitch.writeValue(0);
  BLE.advertise();

  Serial.println("BLE LED peripheral ready.");
}

void loop() {
  BLEDevice central = BLE.central();
  if (!central) return;

  Serial.print("Central connected: "); Serial.println(central.address());

  while (central.connected()) {
    if (!ledSwitch.written()) continue;

    if (ledSwitch.value()) {
      Serial.println("LED → ON");
      digitalWrite(LED_PIN, HIGH);
    } else {
      Serial.println("LED → OFF");
      digitalWrite(LED_PIN, LOW);
    }
  }

  Serial.print("Central disconnected: "); Serial.println(central.address());
}
