#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "averaging.h"
#include "chameleon.h"
#include "colours.h"

constexpr int PIN = 12;
constexpr int NUMPIXELS = 12;

constexpr int TPS = 10;//ticks per second
constexpr int ROLVALLEN = 5;//rolling value length

constexpr double warnThreshold = 70.7;
constexpr double alertThreshold = 106;
uint32_t normalColour = WHITE;
constexpr int numWarnCols = 3;
const uint32_t warningColours[numWarnCols] = {WHITE, YELLOW, RED};
uint32_t alertColour = RED;

int rollingValues[ROLVALLEN * TPS] = {0};
int rollingIndex = -1;//note:first run starts from 0 this way because ++ ykykykyk

Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

double createRollingAverage(int &rollingIndex, int rollingValues[], 
  int size, //size of the rollingValues array
  char averageType = 'r' //selects the method used to average out. r is RMS, m is mean, M is max, z is median(中)
); //reads the input from the mike and updates rollingValues accordingly
double stdevLoudness(int sampleNum);//calculates the loudness based on the standard deviation.

void setup() {
  strip.begin();
  Serial.begin(9600);
  strip.show();
}

void loop() {
  double rollingAverage = createRollingAverage(rollingIndex, rollingValues, ROLVALLEN*TPS,'r'); 
  Serial.println(rollingAverage);
  if(rollingAverage < warnThreshold) strip.fill(normalColour, 0, NUMPIXELS);
  else if(rollingAverage<alertThreshold) multicolInputBasedGradient(strip, warningColours, numWarnCols, warnThreshold, alertThreshold, rollingAverage);
  else flashStrip(strip, NUMPIXELS, alertColour, 100);
  strip.show();
  delay(1000/TPS);
}

void tmp(){};

double stdevLoudness(int sampleNum){
  long long sumSq = 0;
  long long sum = 0;
  for(int i = 0; i<sampleNum; ++i){
    long reading = analogRead(A0);
    sumSq += reading*reading;
    sum += reading;
  }
  long long diff = (sumSq*sampleNum-(sum*sum));
  return sqrt((double)diff/sampleNum);
}

double createRollingAverage(int &rollingIndex, int rollingValues[], int size, char averageType){
  double loudness = stdevLoudness(200);
  rollingValues[++rollingIndex %= size] = (loudness*10+0.5);
  switch(averageType){
    case 'm': return averages::average(rollingValues, size);
    case 'M': return averages::maxArray(rollingValues, size);
    case 'z': return averages::median(rollingValues, size);
    default: return averages::rootMeanSquare(rollingValues, size); //i lied! rms is actually the default. pray i dont lie further
  }
}