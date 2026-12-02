#include "chameleon.h"
#include <Arduino.h>

void gradient(Adafruit_NeoPixel &strip, int pixelNumber){
  //continuous gradient from green to red. Used for testing the strip
    for(int i = 0; i<=255; i++){
      strip.fill(strip.Color(i, 255-i, 0), 0, pixelNumber);
      strip.show();
      delay(10);
  }
}

void inputBasedGradient(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber){
  //changes it from green to red based on the input value
  strip.fill(strip.Color(noiseValue, 255-noiseValue, 0), 0, pixelNumber);
  strip.show();
}

void flashStrip(Adafruit_NeoPixel &strip, int pixelNumber, uint32_t color, int flashDuration){
  //flahses the strip
  strip.fill(color, 0, pixelNumber);
  strip.show();
  delay(flashDuration);
  strip.fill(strip.Color(0,0,0), 0, pixelNumber);
  strip.show();
  delay(flashDuration);
}