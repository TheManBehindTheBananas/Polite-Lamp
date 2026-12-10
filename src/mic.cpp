#include <Arduino.h>
#include <mic.h>

void Mic::recordAndAdd(){
    long reading = analogRead(pin_);
    
    sumSq += reading*reading;
    sum += reading;
    ++sampleNum;
}

double Mic::getStdLoudness(){
    if(sampleNum<=0)sampleNum=1;
    long long diff = (sumSq*sampleNum-(sum*sum));
    double loudness = sqrt((double)diff)/sampleNum;
    sumSq=0;
    sum=0;
    sampleNum=0;
    return loudness;
}