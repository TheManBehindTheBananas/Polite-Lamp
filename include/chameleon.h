#pragma once
#include <Adafruit_NeoPixel.h>

namespace chameleon{
    void gradient(Adafruit_NeoPixel &strip, int pixelNumber);//gradient function for testing. turns it from green to red once. Has a delay at the end to allow for it to be placed alone in loop
    void multicolInputBasedGradient(Adafruit_NeoPixel &strip, const uint32_t colours[], //list of colours to flash between
        int colourLen,//total number of colours
        double startValue, double endValue, double progress);//forms a gradient between multiple colours
    void inputBasedGradient(Adafruit_NeoPixel &strip, uint32_t startColour, uint32_t endColour,
                            double startValue, double endValue, double progress);//forms a gradient between two colours based 
    void flashStrip(Adafruit_NeoPixel &strip, int pixelNumber, uint32_t color, int flashDuration);//flashes you by stripping
}