// Ashwin Paudel
// Connects to a WPA2 network and prints network info to Serial.
// Rechecks the connection every 10 seconds in the main loop.
// Board: Arduino Uno R4 WiFi

#include <WiFiS3.h>
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
int  wifiStatus = WL_IDLE_STATUS;

void printMAC(byte mac[]) {
  for (int i = 5; i >= 0; i--) {
    if (mac[i] < 16) Serial.print("0");
    Serial.print(mac[i], HEX);
    if (i > 0) Serial.print(":");
  }
  Serial.println();
}

void printNetworkDetails() {
  Serial.print("SSID:       "); Serial.println(WiFi.SSID());
  Serial.print("IP address: "); Serial.println(WiFi.localIP());

  byte mac[6];
  WiFi.macAddress(mac);
  Serial.print("MAC:        "); printMAC(mac);

  byte bssid[6];
  WiFi.BSSID(bssid);
  Serial.print("BSSID:      "); printMAC(bssid);

  Serial.print("RSSI:       "); Serial.print(WiFi.RSSI()); Serial.println(" dBm");
  Serial.print("Encryption: "); Serial.println(WiFi.encryptionType(), HEX);
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  while (!Serial);

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("WiFi module not found!"); while (true);
  }
  if (WiFi.firmwareVersion() < WIFI_FIRMWARE_LATEST_VERSION)
    Serial.println("Consider updating firmware.");

  while (wifiStatus != WL_CONNECTED) {
    Serial.print("Connecting to "); Serial.println(ssid);
    wifiStatus = WiFi.begin(ssid, pass);
    delay(10000);
  }

  Serial.println("Connected!");
  printNetworkDetails();
}

void loop() {
  delay(10000);
  printNetworkDetails();
}
