#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "averaging.h"
#include "chameleon.h"
#include "colours.h"

constexpr int LED_PIN = 12;
constexpr int NUMPIXELS = 12;

constexpr int TPS = 10;//ticks per second
constexpr int ROLVALLEN = 5;//rolling value length
uint32_t deadline = 0;//at the end of deadline rollingvalues is updated and the strip is too

constexpr int SCALE = 10;//rollingaverage can be decimal. this one scales it before inting so the gradient is nicer
constexpr double warnThreshold = 70.7;//will have to be adjusted based on scale in the future
constexpr double alertThreshold = 106;//will have to be adjusted based on scale in the future
uint32_t normalColour = WHITE;
constexpr int numWarnCols = 3;
const uint32_t warningColours[numWarnCols] = {WHITE, YELLOW, RED};
uint32_t alertColour = RED;

int rollingValues[ROLVALLEN * TPS] = {0};
int rollingIndex = -1;//note:first run starts from 0 this way because ++ ykykykyk

Adafruit_NeoPixel strip(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

double createRollingAverage(int &rollingIndex, int rollingValues[], 
  int size, //size of the rollingValues array
  double loudness,
  char averageType = 'r' //selects the method used to average out. r is RMS, m is mean, M is max, z is median(中)
  ); //reads the input from the mike and updates rollingValues accordingly
double stdLoudness(bool roundDone);

void setup() {
  strip.begin();
  Serial.begin(9600);
  strip.show();
  deadline = millis()+1000/TPS;
}

void loop() {
  if((int32_t)(millis()-deadline)<=0){//if its not at the deadline. doing this makes it fine even during the overflow
    stdLoudness(false);//records the standard loudness
  }
  else{
    double loudness = stdLoudness(true);//retrieve the loudness, and reset all to 0
    double rollingAverage = createRollingAverage(rollingIndex, rollingValues, ROLVALLEN*TPS, loudness, 'r');
    Serial.println(rollingAverage);
    if(rollingAverage < warnThreshold) strip.fill(normalColour, 0, NUMPIXELS);
    else if(rollingAverage<alertThreshold) multicolInputBasedGradient(strip, warningColours, numWarnCols, warnThreshold, alertThreshold, rollingAverage);
    else flashStrip(strip, NUMPIXELS, alertColour, 200);
    strip.show();
    deadline += 1000/TPS;
  }
}

void tmp(){};

double stdLoudness(bool roundDone){
  static long long sumSq = 0, sum = 0,sampleNum = 0;
  if(roundDone){
    if(sampleNum<=0)sampleNum=1;
    long long diff = (sumSq*sampleNum-(sum*sum));
    double loudness = sqrt((double)diff)/sampleNum;
    sumSq=0;
    sum=0;
    sampleNum=0;
    return loudness;
  }
  else{
    long reading = analogRead(A0);
    sumSq += reading*reading;
    sum += reading;
    ++sampleNum;
    return 0;
  }
}

double createRollingAverage(int &rollingIndex, int rollingValues[], int size, double loudness, char averageType){
  rollingValues[++rollingIndex %= size] = (loudness*SCALE+0.5);
  switch(averageType){
    case 'm': return averages::average(rollingValues, size);
    case 'M': return averages::maxArray(rollingValues, size);
    case 'z': return averages::median(rollingValues, size);
    default: return averages::rootMeanSquare(rollingValues, size); //i lied! rms is actually the default. pray i dont lie further
  }
}