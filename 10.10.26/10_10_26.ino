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
const uint16_t END_SCREEN_DURATION = 1200;

enum Direction : uint8_t { UP, RIGHT, DOWN, LEFT };

struct Point {
  uint8_t x;
  uint8_t y;
};

Point snake[LED_COUNT];
Point food;
uint16_t snakeLength = 3;
Direction direction = RIGHT;
bool gameOver = false;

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
  // Umkehr um 180 Grad ignorieren, sonst faehrt die Schlange in sich selbst
  if ((direction == UP && newDirection == DOWN) ||
      (direction == DOWN && newDirection == UP) ||
      (direction == LEFT && newDirection == RIGHT) ||
      (direction == RIGHT && newDirection == LEFT)) {
    return;
  }

  direction = newDirection;
}

void handleInput() {
  // TODO: Taster oder Joystick lesen und setDirection(...) aufrufen.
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
  uint8_t x;
  uint8_t y;
  do {
    x = random(MATRIX_WIDTH);
    y = random(MATRIX_HEIGHT);
  } while (isSnakeAt(x, y));
  food = {x, y};
}

void startGame() {
  snakeLength = 3;
  snake[0] = {MATRIX_WIDTH / 2, MATRIX_HEIGHT / 2};
  snake[1] = {static_cast<uint8_t>(snake[0].x - 1), snake[0].y};
  snake[2] = {static_cast<uint8_t>(snake[0].x - 2), snake[0].y};
  direction = RIGHT;
  gameOver = false;
  placeFood();
}

// Gibt false zurueck, wenn die Schlange gegen die Wand oder sich selbst faehrt
bool advanceSnake() {
  Point next = snake[0];

  switch (direction) {
    case UP:
      if (next.y == 0) return false;
      next.y--;
      break;
    case RIGHT:
      if (next.x >= MATRIX_WIDTH - 1) return false;
      next.x++;
      break;
    case DOWN:
      if (next.y >= MATRIX_HEIGHT - 1) return false;
      next.y++;
      break;
    case LEFT:
      if (next.x == 0) return false;
      next.x--;
      break;
  }

  if (isSnakeAt(next.x, next.y)) {
    return false;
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
  return true;
}

void drawGame() {
  strip.clear();

  setPixelXY(food.x, food.y, strip.Color(255, 80, 0));

  for (uint16_t i = 0; i < snakeLength; i++) {
    uint32_t color;
    if (gameOver) {
      color = strip.Color(255, 0, 0);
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
  Serial.begin(9600);
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  randomSeed(analogRead(A0));
  startGame();
}

void loop() {
  handleInput();

  if (gameOver) {
    drawGame();
    delay(END_SCREEN_DURATION);
    startGame();
    return;
  }

  if (!advanceSnake()) {
    gameOver = true;
    Serial.print("Game over, Laenge: ");
    Serial.println(snakeLength);
  }

  drawGame();
  delay(STEP_INTERVAL);
}
