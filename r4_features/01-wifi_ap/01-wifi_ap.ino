// Ashwin Paudel
// Creates a WiFi Access Point and hosts a tiny web server on it.
// Visit /H or /L from a connected device to toggle the built-in LED.
// Board: Arduino Uno R4 WiFi

#include "WiFiS3.h"
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;

int apStatus = WL_IDLE_STATUS;
WiFiServer server(80);

void printAPInfo() {
  Serial.print("SSID: ");   Serial.println(WiFi.SSID());
  Serial.print("IP:   http://"); Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  Serial.println("Starting Access Point...");

  pinMode(LED_BUILTIN, OUTPUT);

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("No WiFi module found!"); while (true);
  }
  if (WiFi.firmwareVersion() < WIFI_FIRMWARE_LATEST_VERSION)
    Serial.println("Firmware update available.");

  WiFi.config(IPAddress(192, 168, 4, 1));

  apStatus = WiFi.beginAP(ssid, pass);
  if (apStatus != WL_AP_LISTENING) {
    Serial.println("AP creation failed."); while (true);
  }

  delay(10000);
  server.begin();
  printAPInfo();
}

void loop() {
  if (apStatus != WiFi.status()) {
    apStatus = WiFi.status();
    Serial.println(apStatus == WL_AP_CONNECTED ? "Device joined AP." : "Device left AP.");
  }

  WiFiClient client = server.available();
  if (!client) return;

  Serial.println("Client connected.");
  String line = "";

  while (client.connected()) {
    delayMicroseconds(10);
    if (!client.available()) continue;

    char c = client.read();
    Serial.write(c);

    if (c == '\n') {
      if (line.length() == 0) {
        client.println("HTTP/1.1 200 OK");
        client.println("Content-type:text/html");
        client.println();
        client.print("<p style=\"font-size:7vw;\">Click <a href=\"/H\">here</a> to turn LED ON</p>");
        client.print("<p style=\"font-size:7vw;\">Click <a href=\"/L\">here</a> to turn LED OFF</p>");
        client.println();
        break;
      }
      line = "";
    } else if (c != '\r') {
      line += c;
    }

    if (line.endsWith("GET /H")) digitalWrite(LED_BUILTIN, HIGH);
    if (line.endsWith("GET /L")) digitalWrite(LED_BUILTIN, LOW);
  }

  client.stop();
  Serial.println("Client disconnected.");
}
