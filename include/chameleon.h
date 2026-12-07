#include <Adafruit_NeoPixel.h>
#ifndef CHAMELEON_H
#define CHAMELEON_H

void gradient(Adafruit_NeoPixel &strip, int pixelNumber);//gradient function for testing. turns it from green to red once. Has a delay at the end to allow for it to be placed alone in loop
void inputBasedGradient(Adafruit_NeoPixel &strip, uint32_t startColour, uint32_t endColour,
                        double startValue, double endValue, int progress);//forms a gradient between two colours based 
void flashStrip(Adafruit_NeoPixel &strip, int pixelNumber, uint32_t color, int flashDuration);//flashes you by stripping

#endif