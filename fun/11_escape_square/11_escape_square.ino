// Ashwin Paudel
// "Escape Square" — tilt the MPU6050 to guide a pixel through a
// rotating gap in the border of the R4 LED matrix. Each escape
// increases the difficulty (gap moves faster).
// Board: Arduino Uno R4 | Component: GY-87 (MPU6050)
// Library: Adafruit MPU6050

#include "Arduino_LED_Matrix.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 imu;
ArduinoLEDMatrix  matrix;

byte frame[8][12];

int gapPos  = 0;
int side    = 0;  // 0=top, 1=right, 2=bottom, 3=left
int px = 4, py = 3;
int level  = 0;
bool escaped = false;

unsigned long lastGapMove  = 0;
unsigned long lastPixelMove = 0;

void clearFrame()  { memset(frame, 0, sizeof(frame)); }

void drawBorder() {
  for (int r = 0; r < 8; r++)
    for (int c = 0; c < 8; c++)
      if (r == 0 || r == 7 || c == 0 || c == 7)
        frame[r][c] = 1;
}

void cutGap() {
  switch (side) {
    case 0: frame[0][gapPos] = 0; frame[0][gapPos+1] = 0; break;
    case 1: frame[gapPos][7] = 0; frame[gapPos+1][7] = 0; break;
    case 2: frame[7][7-gapPos] = 0; frame[7][6-gapPos] = 0; break;
    case 3: frame[7-gapPos][0] = 0; frame[6-gapPos][0] = 0; break;
  }
}

void redraw() {
  clearFrame();
  drawBorder();
  cutGap();
  frame[py][px] = 1;
}

void advanceGap() {
  if (++gapPos > 5) { gapPos = 0; side = (side + 1) % 4; }
  redraw();
}

void resetPixel() { px = 4; py = 3; frame[py][px] = 1; }

void movePixel() {
  sensors_event_t a, g, t;
  imu.getEvent(&a, &g, &t);
  frame[py][px] = 0;

  if      (a.acceleration.x >  1.0f) py--;
  else if (a.acceleration.x < -1.0f) py++;
  if      (a.acceleration.y >  1.0f) px--;
  else if (a.acceleration.y < -1.0f) px++;

  if (px < 0 || px > 7 || py < 0 || py > 7 || frame[py][px] == 1)
    resetPixel();
  else
    frame[py][px] = 1;
}

void checkEscape() {
  bool hit = false;
  switch (side) {
    case 0: hit = (py == 0 && px >= gapPos && px <= gapPos+2); break;
    case 1: hit = (px == 7 && py >= gapPos && py <= gapPos+2); break;
    case 2: hit = (py == 7 && px >= 5-gapPos && px <= 7-gapPos); break;
    case 3: hit = (px == 0 && py >= 5-gapPos && py <= 7-gapPos); break;
  }
  if (hit) {
    level = (level < 10) ? level + 1 : 0;
    escaped = true;
  }
}

void setup() {
  Serial.begin(9600);
  matrix.begin();
  redraw();
  matrix.loadPixels((uint8_t*)frame, 96);
  matrix.renderFrame(0);

  if (!imu.begin()) { Serial.println("MPU6050 missing!"); while (1) delay(10); }
  imu.setAccelerometerRange(MPU6050_RANGE_2_G);
}

void loop() {
  unsigned long now = millis();

  if (now - lastPixelMove >= 200) {
    movePixel();
    checkEscape();
    lastPixelMove = now;
  }

  if (now - lastGapMove >= (unsigned long)(1020 - level * 100)) {
    advanceGap();
    lastGapMove = now;
  }

  matrix.loadPixels((uint8_t*)frame, 96);
  matrix.renderFrame(0);

  if (escaped) {
    delay(1500);
    escaped = false;
    resetPixel();
  }
}
