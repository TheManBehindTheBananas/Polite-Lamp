#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// put function declarations here:
int myFunction(int, int);

int PIN = 13;
int NUMPIXELS = 12;
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin(); // Initialize the NeoPixel library
  strip.show();  // Turn off all LEDs initially
}

void loop() {
  for(int i = 0; i<=255; i++){
    strip.fill(strip.Color(i, 255-i, 0), 0, NUMPIXELS);
    strip.show();
    delay(10);
  }
  delay(1000);
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}