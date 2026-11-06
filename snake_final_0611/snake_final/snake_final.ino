#include <Adafruit_NeoPixel.h>
#define BUT_LEFT 8
#define BUT_UP 9
#define BUT_RIGHT 10
#define BUT_DOWN 11
#define LED_PIN 6
#define LED_COUNT 272
#define BRIGHTNESS 50  // niedrig halten, 272 LEDs auf voller Helligkeit ziehen viel Strom

#define MATRIX_WIDTH  17
#define MATRIX_HEIGHT 16
#define MATRIX_SERPENTINE 1       // 1 = jede zweite Zeile ist gegenlaeufig verdrahtet
#define MATRIX_ORIGIN_TOP_LEFT 1  // 1 = (0,0) liegt oben links

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

const uint16_t STEP_INTERVAL = 250;
const uint16_t END_SCREEN_DURATION = 1200;

enum Direction : uint8_t { UP, RIGHT, DOWN, LEFT };

struct Point {
  uint8_t x;
  uint8_t y;
};

Point snake[LED_COUNT];
Point food;
uint16_t snakeLength = 3;
Direction direction = DOWN;
bool hasFood = false;
bool gameOver = false;
bool won = false;
uint32_t lastStep = 0;
uint32_t endScreenStarted = 0;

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

void setDirection(Direction newDirection) {
  if ((direction == UP && newDirection == DOWN) ||
      (direction == DOWN && newDirection == UP) ||
      (direction == LEFT && newDirection == RIGHT) ||
      (direction == RIGHT && newDirection == LEFT)) {
    return;
  }

  direction = newDirection;
}

void handleInput() {
  // Taster zwischen Pin und GND, interner Pullup: gedrueckt = LOW
  if (digitalRead(BUT_LEFT) == LOW) {
    setDirection(LEFT);
  }
  if (digitalRead(BUT_UP) == LOW) {
    setDirection(UP);
  }
  if (digitalRead(BUT_RIGHT) == LOW) {
    setDirection(RIGHT);
  }
  if (digitalRead(BUT_DOWN) == LOW) {
    setDirection(DOWN);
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

bool placeFood() {
  for (uint16_t attempt = 0; attempt < 64; attempt++) {
    uint8_t x = random(MATRIX_WIDTH - 1);
    uint8_t y = random(MATRIX_HEIGHT - 1);
    if (!isSnakeAt(x, y) && x != 0 && x != MATRIX_WIDTH && y != 0 && y != MATRIX_HEIGHT) {
      food = {x, y};
      return true;
    }
  }

  for (uint8_t y = 1; y < MATRIX_HEIGHT - 1; y++) {
    for (uint8_t x = 1; x < MATRIX_WIDTH - 1; x++) {
      if (!isSnakeAt(x, y)) {
        food = {x, y};
        return true;
      }
    }
  }

  return false;
}

void startGame() {
  snakeLength = 3;
  snake[0] = {MATRIX_WIDTH / 2, MATRIX_HEIGHT / 2};
  snake[1] = {static_cast<uint8_t>(snake[0].x - 1), snake[0].y};
  snake[2] = {static_cast<uint8_t>(snake[0].x - 2), snake[0].y};
  direction = RIGHT;
  gameOver = false;
  won = false;
  hasFood = placeFood();
  if (!hasFood) {
    won = true;
  }
  lastStep = millis();
}

bool advanceSnake() {
  Point next = snake[0];

  switch (direction) {
    case UP:
      if (next.y == 1) return false;
      next.y--;
      break;
    case RIGHT:
      if (next.x >= MATRIX_WIDTH - 2) return false;
      next.x++;
      break;
    case DOWN:
      if (next.y >= MATRIX_HEIGHT - 2) return false;
      next.y++;
      break;
    case LEFT:
      if (next.x == 1) return false;
      next.x--;
      break;
  }

  bool growing = hasFood && next.x == food.x && next.y == food.y;
  for (uint16_t i = 0; i < snakeLength; i++) {
    bool tailMoves = !growing && i == snakeLength - 1;
    if (!tailMoves && snake[i].x == next.x && snake[i].y == next.y) {
      return false;
    }
  }

  if (growing) {
    snakeLength++;
  }
  for (uint16_t i = snakeLength - 1; i > 0; i--) {
    snake[i] = snake[i - 1];
  }
  snake[0] = next;

  if (growing) {
    hasFood = placeFood();
    if (!hasFood) {
      won = true;
      endScreenStarted = millis();
    }
  }
  return true;
}

void drawGame() {
  strip.clear();

  uint32_t brd_color = strip.Color(0, 0, 70);
  strip.setBrightness(35);
  for (int x = 0; x <= MATRIX_WIDTH - 1; x++) {
    setPixelXY(x, 0, brd_color);
  }
  for (int x = 0; x <= MATRIX_WIDTH - 1; x++) {
    setPixelXY(x, MATRIX_HEIGHT - 1, brd_color);
  }
  for (int y = 0; y <= MATRIX_HEIGHT - 1; y++) {
    setPixelXY(0, y, brd_color);
  }
  for (int y = 0; y <= MATRIX_HEIGHT - 1; y++) {
    setPixelXY(MATRIX_WIDTH - 1, y, brd_color);
  }

  strip.setBrightness(BRIGHTNESS);

  if (hasFood) {
    setPixelXY(food.x, food.y, strip.Color(255, 80, 0));
  }

  for (uint16_t i = 0; i < snakeLength; i++) {
    uint32_t color;
    if (gameOver) {
      color = strip.Color(255, 0, 0);
    } else if (won) {
      color = strip.Color(0, 180, 255);
    } else if (i == 0) {
      color = strip.Color(0, 255, 40);
    } else {
      color = strip.Color(0, 140, 0);
    }
    setPixelXY(snake[i].x, snake[i].y, color);
  }

  strip.show();
}

void setup() {
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  randomSeed(analogRead(A0));
  pinMode(BUT_LEFT, INPUT_PULLUP);
  pinMode(BUT_UP, INPUT_PULLUP);
  pinMode(BUT_RIGHT, INPUT_PULLUP);
  pinMode(BUT_DOWN, INPUT_PULLUP);
  startGame();
}

void loop() {
  handleInput();
  uint32_t now = millis();

  if (gameOver || won) {
    if (now - endScreenStarted >= END_SCREEN_DURATION) {
      startGame();
    }
  } else if (now - lastStep >= STEP_INTERVAL) {
    lastStep = now;
    if (!advanceSnake()) {
      gameOver = true;
      endScreenStarted = now;
    }
  }

  drawGame();
}