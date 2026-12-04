#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "averaging.h"
#include "chameleon.h"

int PIN = 13;
int NUMPIXELS = 12;

Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
uint32_t RED = strip.Color(255, 0, 0);
uint32_t GREEN = strip.Color(0, 255, 0);
uint32_t BLUE = strip.Color(0, 0, 255);
uint32_t YELLOW = strip.Color(255, 255, 0);

int rollingValues[50] = {0};//at 10 reads/second this is the last 5 seconds
int rollingIndex = 0;

void dataCollector();  //collects data on noise. has to be paired with datacollector.py at the same time.(upon data collection completion, use arduinoToDB to generate a new GRATIO)
int createRollingAverage(int &rollingIndex, int rollingValues[], 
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
  int raDb = createRollingAverage(rollingIndex, rollingValues, 50,300,'r',false);
  Serial.println(raDb);
  //update these numbers once we get the actual geometry!!!
  if(raDb < 60) strip.fill(GREEN, 0, NUMPIXELS);
  else if(raDb < 70) inputBasedGradient(strip, map(raDb, 60, 70, 0, 255), NUMPIXELS);
  else flashStrip(strip, NUMPIXELS, RED, 100);
  strip.show();
  delay(100);}

void tmp(){
  //tmp store do not use
}

void dataCollector(){
  Serial.println(analogRead(A0));
  delay(100);
}

int createRollingAverage(int &rollingIndex, int rollingValues[], int size, int treshold, char averageType, bool shouldMax){
  int reading = analogRead(A0);
  if (reading<treshold){
    if (shouldMax) reading = 1023;
    else reading = 2*treshold - reading;
  } 
  rollingValues[++rollingIndex %= size] = reading;
  switch(averageType){
    case 'm': return averages::average(rollingValues, size)*GRATIO;
    case 'M': return averages::maxArray(rollingValues, size)*GRATIO;
    case 'z': return averages::median(rollingValues, size)*GRATIO;
    default: return averages::rootMeanSquare(rollingValues, size)*GRATIO; //i lied! rms is actually the default. pray i dont lie further
  }
}

//TODO:maybe instead of flipping it should just default to max?