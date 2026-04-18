// Ashwin Paudel
// Reads pin A0 at four different ADC resolutions (8, 10, 12, 14-bit)
// and prints all readings on one line so you can compare them.
// Board: Arduino Uno R4

void setup() {
  Serial.begin(9600);
}

void loop() {
  analogReadResolution(10);
  int r10 = analogRead(A0);

  analogReadResolution(12);
  int r12 = analogRead(A0);

  analogReadResolution(14);
  int r14 = analogRead(A0);

  analogReadResolution(8);
  int r8  = analogRead(A0);

  Serial.print("8-bit: ");  Serial.print(r8);
  Serial.print("  10-bit: "); Serial.print(r10);
  Serial.print("  12-bit: "); Serial.print(r12);
  Serial.print("  14-bit: "); Serial.println(r14);

  delay(100);
}
