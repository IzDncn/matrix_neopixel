#include <Adafruit_NeoPixel.h>
#define LED_PIN 6
#define LED_COUNT 272
#define BRIGHTNESS 100  // niedrig halten, 272 LEDs auf voller Helligkeit ziehen viel Strom

#define MATRIX_WIDTH  17
#define MATRIX_HEIGHT 16
#define MATRIX_SERPENTINE 1       // 1 = jede zweite Zeile ist gegenlaeufig verdrahtet
#define MATRIX_ORIGIN_TOP_LEFT 1  // 1 = (0,0) liegt oben links

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

const uint16_t STEP_INTERVAL = 250;

enum Direction : uint8_t { UP, RIGHT, DOWN, LEFT };

struct Point {
  uint8_t x;
  uint8_t y;
};

// Laenge ist jetzt variabel, maximal so viele Segmente wie die Matrix Felder hat
Point snake[LED_COUNT];
Point food;
uint16_t snakeLength = 3;
Direction direction = RIGHT;

int16_t XY(uint8_t x, uint8_t y) {
  if (x >= MATRIX_WIDTH || y >= MATRIX_HEIGHT) {
    return -1;
  }

  uint8_t row = MATRIX_ORIGIN_TOP_LEFT ? y : (MATRIX_HEIGHT - 1 - y);
  uint16_t index;

#if MATRIX_SERPENTINE
  if (row & 0x01) {
    index = (uint16_t)row * MATRIX_WIDTH + (MATRIX_WIDTH - 1 - x);
  } else {
    index = (uint16_t)row * MATRIX_WIDTH + x;
  }
#else
  index = (uint16_t)row * MATRIX_WIDTH + x;
#endif

  return (int16_t)index;
}

void setPixelXY(uint8_t x, uint8_t y, uint32_t color) {
  int16_t index = XY(x, y);
  if (index >= 0) {
    strip.setPixelColor((uint16_t)index, color);
  }
}

bool isSnakeAt(uint8_t x, uint8_t y) {
  for (uint16_t i = 0; i < snakeLength; i++) {
    if (snake[i].x == x && snake[i].y == y) {
      return true;
    }
  }
  return false;
}

void placeFood() {
  // Zufaellig wuerfeln bis ein freies Feld getroffen wird
  uint8_t x;
  uint8_t y;
  do {
    x = random(MATRIX_WIDTH);
    y = random(MATRIX_HEIGHT);
  } while (isSnakeAt(x, y));
  food = {x, y};
}

void initSnake() {
  snakeLength = 3;
  snake[0] = {MATRIX_WIDTH / 2, MATRIX_HEIGHT / 2};
  snake[1] = {static_cast<uint8_t>(snake[0].x - 1), snake[0].y};
  snake[2] = {static_cast<uint8_t>(snake[0].x - 2), snake[0].y};
  direction = RIGHT;
  placeFood();
}

// TEMPORAER zum Testen, solange es noch keine Steuerung gibt:
// dreht die Schlange zufaellig nach links oder rechts (nie um 180 Grad)
void randomTurn() {
  if (random(4) == 0) {
    if (random(2) == 0) {
      direction = (Direction)((direction + 1) & 0x03);
    } else {
      direction = (Direction)((direction + 3) & 0x03);
    }
  }
}

void moveSnake() {
  Point next = snake[0];

  // Weiterhin ohne Wand-Kollision (Wrap-Around)
  switch (direction) {
    case UP:
      next.y = (next.y + MATRIX_HEIGHT - 1) % MATRIX_HEIGHT;
      break;
    case RIGHT:
      next.x = (next.x + 1) % MATRIX_WIDTH;
      break;
    case DOWN:
      next.y = (next.y + 1) % MATRIX_HEIGHT;
      break;
    case LEFT:
      next.x = (next.x + MATRIX_WIDTH - 1) % MATRIX_WIDTH;
      break;
  }

  bool growing = (next.x == food.x && next.y == food.y);
  if (growing) {
    snakeLength++;
  }

  for (uint16_t i = snakeLength - 1; i > 0; i--) {
    snake[i] = snake[i - 1];
  }
  snake[0] = next;

  if (growing) {
    placeFood();
  }
}

void drawGame() {
  strip.clear();

  setPixelXY(food.x, food.y, strip.Color(255, 80, 0));

  for (uint16_t i = 0; i < snakeLength; i++) {
    if (i == 0) {
      setPixelXY(snake[i].x, snake[i].y, strip.Color(0, 255, 40));
    } else {
      setPixelXY(snake[i].x, snake[i].y, strip.Color(0, 140, 0));
    }
  }

  strip.show();
}

void setup() {
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  randomSeed(analogRead(A0));  // A0 bleibt unbelegt -> Rauschen als Zufallsquelle
  initSnake();
}

void loop() {
  randomTurn();
  moveSnake();
  drawGame();
  delay(STEP_INTERVAL);
}
