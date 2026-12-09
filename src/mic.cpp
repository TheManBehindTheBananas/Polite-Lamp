#include <Arduino.h>
#include <mic.h>

class Mic{
    public:
        explicit Mic(uint8_t pin) : pin_(pin) {}

        void recordAndAdd(){
            long reading = analogRead(pin_);
            sumSq += reading*reading;
            sum += reading;
            ++sampleNum;
        }

        double getStdLoudness(){
            if(sampleNum<=0)sampleNum=1;
            long long diff = (sumSq*sampleNum-(sum*sum));
            double loudness = sqrt((double)diff)/sampleNum;
            sumSq=0;
            sum=0;
            sampleNum=0;
            return loudness;
        }
    private:
        const int pin_;
        long long sumSq = 0, sum = 0,sampleNum = 0;
};
