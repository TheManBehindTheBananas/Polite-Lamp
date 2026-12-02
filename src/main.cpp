#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// put function declarations here:
int myFunction(int, int);
void gradient(Adafruit_NeoPixel strip);

int PIN = 13;
int NUMPIXELS = 12;
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin(); // Initialize the NeoPixel library
  strip.show();  // Turn off all LEDs initially
  Serial.begin(9600);
}

void loop() {
  gradient(strip);
  delay(1000);
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}

void gradient(Adafruit_NeoPixel strip){
    for(int i = 0; i<=255; i++){
      strip.fill(strip.Color(i, 255-i, 0), 0, NUMPIXELS);
      strip.show();
      delay(10);
  }
}