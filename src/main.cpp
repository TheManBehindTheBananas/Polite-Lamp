#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "averaging.h"
#include "chameleon.h"
#include "colours.h"

constexpr int PIN = 12;
constexpr int NUMPIXELS = 12;

constexpr int TPS = 10;//ticks per second
constexpr int ROLVALLEN = 5;//rolling value length

constexpr double warnThreshold = 354;
constexpr double alertThreshold = 363;
uint32_t normalColour = WHITE;
constexpr int numWarnCols = 3;
const uint32_t warningColours[numWarnCols] = {WHITE, YELLOW, RED};
uint32_t alertColour = RED;

int rollingValues[ROLVALLEN * TPS] = {0};
int rollingIndex = -1;//note:first run starts from 0 this way because ++ ykykykyk

Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

void dataCollector();  //collects data on noise. has to be paired with datacollector.py at the same time.(upon data collection completion, use arduinoToDB to generate a new GRATIO)
double createRollingAverage(int &rollingIndex, int rollingValues[], 
  int size, //size of the rollingValues array
  int treshold = 300, //when recieving loud inputs the mike gets scared and outputs 0. This is the treshold, around which values lower are reflected. Defaults to 300
  char averageType = 'r', //selects the method used to average out. r is RMS, m is mean, M is max, z is median(中)
  bool shouldMax = false //maxes out values below the treshold if true, flips them if false
); //reads the input from the mike and updates rollingValues accordingly

void setup() {
  strip.begin();
  Serial.begin(9600);
  strip.show();
}

void loop() {
  double rollingAverage = createRollingAverage(rollingIndex, rollingValues, ROLVALLEN*TPS,300,'r',false);  
  if(rollingAverage < warnThreshold) strip.fill(normalColour, 0, NUMPIXELS);
  else if(rollingAverage<alertThreshold) multicolInputBasedGradient(strip, warningColours, numWarnCols, warnThreshold, alertThreshold, rollingAverage);
  else flashStrip(strip, NUMPIXELS, alertColour, 100);
  strip.show();
  delay(1000/TPS);
}

void tmp(){
  //int raDb = 67;
  //tmp store do not use
  int reading = analogRead(A0);
  if (reading<300) reading = 600 - reading;
}

void dataCollector(){
  Serial.println(analogRead(A0));
  delay(100);
}

double createRollingAverage(int &rollingIndex, int rollingValues[], int size, int treshold, char averageType, bool shouldMax){
  int reading = analogRead(A0);
  if (reading<treshold){
    if (shouldMax) reading = 1023;//1023 is the max it can give out
    else reading = 2*treshold - reading;
  } 
  rollingValues[++rollingIndex %= size] = reading;
  switch(averageType){
    case 'm': return averages::average(rollingValues, size);
    case 'M': return averages::maxArray(rollingValues, size);
    case 'z': return averages::median(rollingValues, size);
    default: return averages::rootMeanSquare(rollingValues, size); //i lied! rms is actually the default. pray i dont lie further
  }
}