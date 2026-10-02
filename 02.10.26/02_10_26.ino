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
const uint8_t SNAKE_LENGTH = 3;

enum Direction : uint8_t { UP, RIGHT, DOWN, LEFT };

struct Point {
  uint8_t x;
  uint8_t y;
};

Point snake[SNAKE_LENGTH];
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

void initSnake() {
  // Start in der Mitte, Kopf zeigt nach rechts
  snake[0] = {MATRIX_WIDTH / 2, MATRIX_HEIGHT / 2};
  snake[1] = {static_cast<uint8_t>(snake[0].x - 1), snake[0].y};
  snake[2] = {static_cast<uint8_t>(snake[0].x - 2), snake[0].y};
  direction = RIGHT;
}

void moveSnake() {
  Point next = snake[0];

  // Erstmal ohne Wand-Kollision: am Rand kommt die Schlange auf der Gegenseite wieder raus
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

  // Koerper nachziehen: jedes Segment rutscht auf den Platz des Vorgaengers
  for (uint8_t i = SNAKE_LENGTH - 1; i > 0; i--) {
    snake[i] = snake[i - 1];
  }
  snake[0] = next;
}

void drawSnake() {
  strip.clear();
  for (uint8_t i = 0; i < SNAKE_LENGTH; i++) {
    if (i == 0) {
      setPixelXY(snake[i].x, snake[i].y, strip.Color(0, 255, 40));  // Kopf heller
    } else {
      setPixelXY(snake[i].x, snake[i].y, strip.Color(0, 140, 0));
    }
  }
  strip.show();
}

void setup() {
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  initSnake();
}

void loop() {
  moveSnake();
  drawSnake();
  delay(STEP_INTERVAL);
}
