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

void multicolInputBasedGradient(Adafruit_NeoPixel &strip, const uint32_t colours[], int colourLen,
                        double startValue, double endValue, double progress){
                          if(colourLen<2) return;
                          int segments = colourLen-1;
                          double segmentWidth = (endValue-startValue)/segments;
                          int i = (int)((progress-startValue)/segmentWidth);
                          if(i<0) i = 0;
                          else if (i>segments-1) i = segments - 1;
                          inputBasedGradient(strip, colours[i], colours[i+1], 
                            (segmentWidth)*i+startValue, 
                            (segmentWidth)*(i+1)+startValue, progress);
                        }

void inputBasedGradient(Adafruit_NeoPixel &strip, uint32_t startColour, uint32_t endColour,
                        double startValue, double endValue, double progress) {//we need to find out how this works!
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
  static bool isOn = 0;
  bool shouldOn = (millis()/flashDuration)%2;
  if(isOn && !shouldOn){
    strip.fill(strip.Color(0,0,0), 0, pixelNumber);
    isOn = false;
  }
  else if (!isOn && shouldOn){
    isOn = true;
    strip.fill(color, 0, pixelNumber);
  }
}