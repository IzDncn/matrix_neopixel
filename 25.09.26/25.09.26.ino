#include <Adafruit_NeoPixel.h>
#define LED_PIN 6
#define LED_COUNT 272
#define BRIGHTNESS 100  // niedrig halten, 272 LEDs auf voller Helligkeit ziehen viel Strom

#define MATRIX_WIDTH  17
#define MATRIX_HEIGHT 16
#define MATRIX_SERPENTINE 1       // 1 = jede zweite Zeile ist gegenlaeufig verdrahtet
#define MATRIX_ORIGIN_TOP_LEFT 1  // 1 = (0,0) liegt oben links

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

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

void setup() {
  strip.begin();
  strip.show(); // Alle aus
}

void loop() {
  strip.clear();
  for (uint8_t y = 0; y < MATRIX_HEIGHT; y++) {
    for (uint8_t x = 0; x < MATRIX_WIDTH; x++) {
      setPixelXY(x, y, strip.Color(255, 255, 255));
      strip.show();
      delay(50);
      setPixelXY(x, y, strip.Color(0, 0, 0));
    }
  }
}