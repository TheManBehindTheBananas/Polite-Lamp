#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "averaging.h"

void gradient(Adafruit_NeoPixel &strip, int pixelNumber);
void setColorFromNoise(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber);
void readNoiseandSetColor(Adafruit_NeoPixel &strip, int pixelNumber);
void updateRunningValues(int runningValues[], int& runningIndex, int size, int minValue, int maxValue);
void flashStrip(Adafruit_NeoPixel &strip, int pixelNumber, uint32_t color, int flashDuration);//ayo?

int PIN = 13;
int NUMPIXELS = 12;
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
uint32_t RED = strip.Color(255, 0, 0);
uint32_t GREEN = strip.Color(0, 255, 0);
uint32_t BLUE = strip.Color(0, 0, 255);

int runningValues[50] = {0};//at 10 reads/second this is the last 5 seconds
int runningIndex = 0;

void setup() {
  strip.begin(); // Initialize the NeoPixel library
  strip.show();  // Turn off all LEDs initially
  Serial.begin(9600);
}

void loop() {
  updateRunningValues(runningValues, runningIndex, 50, 0, 255);
  setColorFromNoise(strip, rootMeanSquare(runningValues, 50), NUMPIXELS);
  Serial.println(runningValues[runningIndex]);
  delay(100);
}

void temp(){
  //my rubbish bin for stuff when loop is being tested DO NOT USE IN ACTUAL CODE
}

void gradient(Adafruit_NeoPixel &strip, int pixelNumber){
  //continuous gradient from green to red. Used for testing the strip
    for(int i = 0; i<=255; i++){
      strip.fill(strip.Color(i, 255-i, 0), 0, pixelNumber);
      strip.show();
      delay(10);
  }
}

void setColorFromNoise(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber){
  //sets the color of the strip based on a noise value. Noisevalue has to be constrained between 0 and 255
  //probably not worth a a function lol
  strip.fill(strip.Color(noiseValue, 255-noiseValue, 0), 0, pixelNumber);
  strip.show();
}

void updateRunningValues(int runningValues[], int& runningIndex, int size, int minValue, int maxValue){
  int noiseValue = analogRead(A0);  
  noiseValue -= 175;//magic number here is to get it within the range of 0 to 255 agar agar. need to change once put inside the structure
  noiseValue = constrain(noiseValue, minValue, maxValue);
  ++runningIndex %= size;
  runningValues[runningIndex] = noiseValue;
}

void flashStrip(Adafruit_NeoPixel &strip, int pixelNumber, uint32_t color, int flashDuration){
  //flahses the strip
  strip.fill(color, 0, pixelNumber);
  strip.show();
  delay(flashDuration);
  strip.fill(strip.Color(0,0,0), 0, pixelNumber);
  strip.show();
  delay(flashDuration);
}