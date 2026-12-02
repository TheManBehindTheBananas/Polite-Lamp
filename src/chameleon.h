#include <Adafruit_NeoPixel.h>
#ifndef chameleon.h
#define chameleon.h

void gradient(Adafruit_NeoPixel &strip, int pixelNumber);
void setColorFromNoise(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber);
void flashStrip(Adafruit_NeoPixel &strip, int pixelNumber, uint32_t color, int flashDuration);//ayo?

#endif