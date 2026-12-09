#include <Arduino.h>

class Mic{
    public:
        explicit Mic(uint8_t pin) : pin_(pin) {}

        void recordAndAdd();

        double getStdLoudness();
    private:
        const int pin_;
};
