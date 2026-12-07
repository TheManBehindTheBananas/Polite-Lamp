#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "averaging.h"
#include "chameleon.h"

int PIN = 12;
int NUMPIXELS = 12;

double yellowTreshold = 354;
double redFlashTreshold = 363;


Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
uint32_t RED = strip.Color(255, 0, 0);
uint32_t GREEN = strip.Color(0, 255, 0);
uint32_t BLUE = strip.Color(0, 0, 255);
uint32_t YELLOW = strip.Color(175, 175, 0);
uint32_t WHITE = strip.Color(67,67,75);//make it softer colour when normal! so it oesnt disturb+people less used to it

int rollingValues[50] = {0};//at 10 reads/second this is the last 5 seconds
int rollingIndex = 0;

void dataCollector();  //collects data on noise. has to be paired with datacollector.py at the same time.(upon data collection completion, use arduinoToDB to generate a new GRATIO)
int reMapTFF(double trm, int bottomTreshold, int topTreshold);//im gonna cry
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
  double rollingAverage = createRollingAverage(rollingIndex, rollingValues, 50,300,'r',false);  
  if(rollingAverage < yellowTreshold) strip.fill(GREEN, 0, NUMPIXELS);
  else if(rollingAverage < redFlashTreshold){
    Serial.println(reMapTFF(rollingAverage, yellowTreshold, redFlashTreshold));
    inputBasedGradient(strip, reMapTFF(rollingAverage, yellowTreshold, redFlashTreshold), NUMPIXELS);
  }
  else flashStrip(strip, NUMPIXELS, RED, 100);
  strip.show();
  delay(100);
}

void tmp(){
  int raDb = 67;
  //tmp store do not use

  int reading = analogRead(A0);
  if (reading<300) reading = 600 - reading;
  
  Serial.println(raDb);
  //Serial.println((double)reading*GRATIO);

  delay(100);
}

int reMapTFF(double trm, int bottomTreshold, int topTreshold){
  return ((trm-(double)bottomTreshold)/(double)(topTreshold-bottomTreshold))*255;
}//TODO:MAKE IT SO THAT THE GRADIENT CAN BE CHANGED EASILY AND INTERPOLATE BETWEEN THE DIFFERENT DATAPOINTS

void dataCollector(){
  Serial.println(analogRead(A0));
  delay(100);
}

double createRollingAverage(int &rollingIndex, int rollingValues[], int size, int treshold, char averageType, bool shouldMax){
  int reading = analogRead(A0);
  if (reading<treshold){
    if (shouldMax) reading = 1023;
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