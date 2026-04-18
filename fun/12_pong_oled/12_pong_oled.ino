// Ashwin Paudel
// Two-player Pong on a 128x64 OLED. Up/Down buttons move the player paddle;
// the CPU paddle tracks the ball automatically. Ball speeds up on every hit.
// Board: Arduino Uno R4 | Components: OLED SSD1306, 2x Buttons
// Libraries: Adafruit SSD1306, Adafruit GFX

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define BTN_UP   3
#define BTN_DOWN 2

#define SCR_W  128
#define SCR_H  64

Adafruit_SSD1306 oled(SCR_W, SCR_H, &Wire, 4);

// Ball
int bx = 64, by = 32;
int8_t bdx = 1, bdy = 1;
int   ballSpeed = 1;
const unsigned long BALL_TICK   = 16;
const unsigned long PADDLE_TICK = 33;

// Paddles
const uint8_t PAD_H   = 16;
const uint8_t CPU_X   = 12;
const uint8_t PLY_X   = 115;
const int     PAD_SPD = 3;
int8_t cpuY = 16, plyY = 16;

uint8_t cpuScore = 0, plyScore = 0;
unsigned long nextBall = 0, nextPaddle = 0;

void drawCourt()    { oled.drawRect(0, 0, SCR_W, SCR_H, WHITE); }

void showScore() {
  oled.fillRect(SCR_W/2 - 20, 10, 60, 10, BLACK);
  oled.setCursor(SCR_W/2 - 20, 10);
  oled.setTextSize(1); oled.setTextColor(WHITE);
  oled.print(cpuScore); oled.print(" - "); oled.print(plyScore);
}

bool hitsPlayer(int ox, int nx) { return ox < PLY_X && nx >= PLY_X && by >= plyY && by <= plyY + PAD_H; }
bool hitsCPU   (int ox, int nx) { return ox > CPU_X && nx <= CPU_X && by >= cpuY && by <= cpuY + PAD_H; }

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(A0));
  bdx = random(0,2)*2-1;
  bdy = random(0,2)*2-1;

  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.display();

  pinMode(BTN_UP,   INPUT);
  pinMode(BTN_DOWN, INPUT);

  oled.clearDisplay();
  drawCourt();
  unsigned long t0 = millis();
  while (millis() - t0 < 2000);
  showScore();
  oled.display();

  nextBall   = millis();
  nextPaddle = nextBall;
}

void loop() {
  bool updated = false;
  unsigned long now = millis();

  static bool upHeld = false, downHeld = false;
  upHeld   |= (digitalRead(BTN_UP)   == LOW);
  downHeld |= (digitalRead(BTN_DOWN) == LOW);

  // Ball update
  if (now > nextBall) {
    int nx = bx + bdx * ballSpeed;
    int ny = by + bdy * ballSpeed;

    if (ny <= 0 || ny >= SCR_H-1) { bdy = -bdy; ny += bdy*2; showScore(); }
    if (hitsCPU(bx, nx))    { bdx = -bdx; nx = CPU_X+1; ballSpeed++; }
    if (hitsPlayer(bx, nx)) { bdx = -bdx; nx = PLY_X-1; ballSpeed++; }

    if (nx <= 0 || nx >= SCR_W-1) {
      if (nx <= 1)   plyScore++;
      if (nx >= 126) cpuScore++;
      showScore();
      ballSpeed = 1; nx = 64;
      bdx = (bdx > 0) ? -1 : 1;
      bdy = (random(0,2) == 0) ? 1 : -1;
    }

    oled.drawPixel(bx, by, BLACK);
    oled.drawPixel(nx, ny, WHITE);
    bx = nx; by = ny;
    nextBall += BALL_TICK;
    updated = true;
  }

  // Paddle update
  if (now > nextPaddle) {
    nextPaddle += PADDLE_TICK;

    // CPU follows ball
    oled.drawFastVLine(CPU_X, cpuY, PAD_H, BLACK);
    if (cpuY + PAD_H/2 > by) cpuY -= PAD_SPD;
    if (cpuY + PAD_H/2 < by) cpuY += PAD_SPD;
    cpuY = constrain(cpuY, 1, 63 - PAD_H);
    oled.drawFastVLine(CPU_X, cpuY, PAD_H, WHITE);

    // Player
    oled.drawFastVLine(PLY_X, plyY, PAD_H, BLACK);
    if (upHeld)   plyY -= PAD_SPD;
    if (downHeld) plyY += PAD_SPD;
    upHeld = downHeld = false;
    plyY = constrain(plyY, 1, 63 - PAD_H);
    oled.drawFastVLine(PLY_X, plyY, PAD_H, WHITE);
    updated = true;
  }

  if (updated) oled.display();
}
