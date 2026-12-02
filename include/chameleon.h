#include <Adafruit_NeoPixel.h>
#ifndef chameleon.h
#define chameleon.h

void gradient(Adafruit_NeoPixel &strip, int pixelNumber);//gradient function for testing. turns it from green to red once. Has a delay at the end to allow for it to be placed alone in loop
void inputBasedGradient(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber);//changes it from green to red based on the input value. 0 is 100% green and 255 is 100% red
void flashStrip(Adafruit_NeoPixel &strip, int pixelNumber, uint32_t color, int flashDuration);//flashes you by stripping

#endif