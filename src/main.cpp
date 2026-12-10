#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "maths.h"
#include "chameleon.h"
#include "colours.h"
#include "mic.h"

constexpr int TPS = 10;//ticks per second
uint32_t deadline = 0;//at the end of deadline rollingvalues is updated and the strip is too

constexpr int SCALE = 10;//rollingaverage can be decimal. this one scales it before inting so the gradient is nicer
constexpr double warnThreshold = 70.7;//will have to be adjusted based on scale in the future
constexpr double alertThreshold = 106;//will have to be adjusted based on scale in the future

const uint32_t colours[] = {GREEN, YELLOW, RED};

Adafruit_NeoPixel strip(12, 12, NEO_GRB + NEO_KHZ800);//pin 12 and 12 leds!
RollingAverage<TPS*5, SCALE> ra;//its 5 seconds long!
Mic mic(A0);//pin is A0

void setup() {
  strip.begin();
  Serial.begin(9600);
  strip.show();
  deadline = millis()+1000/TPS;
}

void loop() {
  if((int32_t)(millis()-deadline)<=0){//if its not at the deadline. doing this makes it fine even during the overflow
    mic.recordAndAdd();
  }
  else{
    double loudness = mic.getStdLoudness();//retrieve the loudness, and reset all to 0
    double rollingAverage = ra.createRollingAverage(loudness, AverageType::RMS);
    Serial.println(rollingAverage);
    if(rollingAverage < warnThreshold) strip.fill(colours[0], 0);
    else if(rollingAverage<alertThreshold) strip.fill(colours[1]);//chameleon::multicolInputBasedGradient(strip, colours, sizeof(colours)/sizeof(colours[0]), warnThreshold, alertThreshold, rollingAverage);
    else chameleon::flashStrip(strip, colours[2], 200);
    strip.show();
    deadline += 1000/TPS;
  }
}