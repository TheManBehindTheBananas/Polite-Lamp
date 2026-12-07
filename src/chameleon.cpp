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

void inputBasedGradient(Adafruit_NeoPixel &strip, uint32_t startColour, uint32_t endColour,
                        double startValue, double endValue, int progress) {//we need to find out how this works!
  double range = endValue - startValue;
  double done = (range == 0) ? 1.0 : (progress - startValue) / range;

  // clamp to 0-1 (also handles startValue > endValue and out-of-range progress)
  if (done < 0.0) done = 0.0;
  if (done > 1.0) done = 1.0;

  uint8_t r1 = (startColour >> 16) & 0xFF;
  uint8_t g1 = (startColour >> 8)  & 0xFF;
  uint8_t b1 =  startColour        & 0xFF;

  uint8_t r2 = (endColour >> 16) & 0xFF;
  uint8_t g2 = (endColour >> 8)  & 0xFF;
  uint8_t b2 =  endColour        & 0xFF;

  uint8_t r = r1 + (r2 - r1) * done + 0.5;  // +0.5 rounds instead of truncating
  uint8_t g = g1 + (g2 - g1) * done + 0.5;
  uint8_t b = b1 + (b2 - b1) * done + 0.5;

  strip.fill(strip.Color(r, g, b));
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