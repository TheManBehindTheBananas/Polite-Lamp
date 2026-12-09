#pragma once
#include <Arduino.h>

class Mic{//mic class that also calculates the standard deviation
    public:
        explicit Mic(uint8_t pin) : pin_(pin) {}
        void recordAndAdd();
        double getStdLoudness();
    private:
        const int pin_;
        long long sumSq = 0, sum = 0,sampleNum = 0;
};
