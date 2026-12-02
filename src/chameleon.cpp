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

void setColorFromNoise(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber){
  //sets the color of the strip based on a noise value. Noisevalue has to be constrained between 0 and 255
  //probably not worth a a function lol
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