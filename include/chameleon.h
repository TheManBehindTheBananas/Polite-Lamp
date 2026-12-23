#pragma once
#include <Adafruit_NeoPixel.h>

namespace chameleon{//functions to change the colour of the strip
    void gradient(Adafruit_NeoPixel &strip);//gradient function for testing. turns it from green to red once. Has a delay at the end to allow for it to be placed alone in loop
    void multicolInputBasedGradient(Adafruit_NeoPixel &strip, const uint32_t colours[], //list of colours to flash between
        int colourLen,//total number of colours
        double startValue, double endValue, double progress);//forms a gradient between multiple colours
    void inputBasedGradient(Adafruit_NeoPixel &strip, uint32_t startColour, uint32_t endColour,
                            double startValue, double endValue, double progress);//forms a gradient between two colours based 
    /**
     * @brief flashes the strip. 
     * @details call it to change the strip to the color it should be, as the delay is handled by millis()
     * 
     * @param strip the led adafruit_neopixel strip
     * @param color the color to flash it to
     * @param flashDuration duration between flashes(ergo, it shows the color for flashDuration and then blank for flashDuration)
     */
    void flashStrip(Adafruit_NeoPixel &strip, uint32_t color, int flashDuration);
}