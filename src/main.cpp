#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "maths.h"
#include "chameleon.h"
#include "colours.h"
#include "mic.h"

constexpr int LED_PIN = 12;
constexpr int NUMPIXELS = 12;

constexpr int TPS = 10;//ticks per second
constexpr int ROLVALLEN = 5;//rolling value length
uint32_t deadline = 0;//at the end of deadline rollingvalues is updated and the strip is too

constexpr int SCALE = 10;//rollingaverage can be decimal. this one scales it before inting so the gradient is nicer
constexpr double warnThreshold = 70.7;//will have to be adjusted based on scale in the future
constexpr double alertThreshold = 106;//will have to be adjusted based on scale in the future

const uint32_t normalColour = WHITE;
constexpr int numWarnCols = 3;
const uint32_t warningColours[numWarnCols] = {normalColour, YELLOW, alertColour};
const uint32_t alertColour = RED;

Adafruit_NeoPixel strip(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);
RollingAverage<TPS*ROLVALLEN, SCALE> ra;
Mic mic(A0);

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
    double rollingAverage = ra.createRollingAverage(loudness, 'r');
    Serial.println(rollingAverage);
    if(rollingAverage < warnThreshold) strip.fill(normalColour, 0, NUMPIXELS);
    else if(rollingAverage<alertThreshold) chameleon::multicolInputBasedGradient(strip, warningColours, numWarnCols, warnThreshold, alertThreshold, rollingAverage);
    else chameleon::flashStrip(strip, NUMPIXELS, alertColour, 200);
    strip.show();
    deadline += 1000/TPS;
  }
}