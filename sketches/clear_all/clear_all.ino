#include <Adafruit_NeoPixel.h>
#define LED_PIN 6
#define LED_COUNT 272

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();
  strip.show(); // Initialize all pixels to 'off'
}

void loop() {
  
}