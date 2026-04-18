// Ashwin Paudel
// Classic Snake on the R4 LED matrix, controlled by a joystick.
// Snake wraps around the edges. Game resets if it bites itself.
// Board: Arduino Uno R4 | Component: Joystick Module

#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;
byte frame[8][12];
byte flat[96];

struct Pt { byte x, y; };

Pt   snake[100];
int  snakeLen = 3;
Pt   food;
int  dir = 0; // 0=up 1=right 2=down 3=left

void generateFood() {
  Pt candidates[96];
  int n = 0;
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 12; x++) {
      bool blocked = false;
      for (int i = 0; i < snakeLen; i++)
        if (snake[i].x == x && snake[i].y == y) { blocked = true; break; }
      if (!blocked) candidates[n++] = { (byte)x, (byte)y };
    }
  }
  food = candidates[random(0, n)];
}

void resetGame() {
  snakeLen = 3;
  snake[0] = { 6, 4 }; snake[1] = { 6, 5 }; snake[2] = { 6, 6 };
  dir = 0;
  generateFood();
}

void moveSnake() {
  for (int i = snakeLen - 1; i > 0; i--) snake[i] = snake[i-1];
  switch (dir) {
    case 0: snake[0].y = (snake[0].y - 1 + 8)  % 8;  break;
    case 1: snake[0].x = (snake[0].x + 1)       % 12; break;
    case 2: snake[0].y = (snake[0].y + 1)       % 8;  break;
    case 3: snake[0].x = (snake[0].x - 1 + 12) % 12; break;
  }
}

void renderFrame() {
  memset(frame, 0, sizeof(frame));
  for (int i = 0; i < snakeLen; i++) frame[snake[i].y][snake[i].x] = 1;
  frame[food.y][food.x] = 1;

  int k = 0;
  for (int y = 0; y < 8; y++)
    for (int x = 0; x < 12; x++)
      flat[k++] = frame[y][x];

  matrix.loadPixels(flat, 96);
  matrix.renderFrame(0);
}

void setup() {
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  matrix.begin();
  resetGame();
}

void loop() {
  int jx = analogRead(A0);
  int jy = analogRead(A1);

  if      (jx > 600 && dir != 3) dir = 1;
  else if (jx < 400 && dir != 1) dir = 3;
  else if (jy > 600 && dir != 0) dir = 2;
  else if (jy < 400 && dir != 2) dir = 0;

  moveSnake();

  // Eat food
  if (snake[0].x == food.x && snake[0].y == food.y) {
    snake[snakeLen] = snake[snakeLen-1];
    snakeLen++;
    generateFood();
  }

  // Self-collision
  for (int i = 1; i < snakeLen; i++) {
    if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
      resetGame();
      break;
    }
  }

  renderFrame();
  delay(200);
}
