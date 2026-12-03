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

int rollingValues[50] = {0};//at 10 reads/second this is the last 5 seconds
int rollingIndex = 0;

void setup() {
  strip.begin();
  Serial.begin(9600);
  strip.show();
}

void loop() {
  Serial.println(analogRead(A0));
  delay(100);
}

void tmp(){
  //tmp store do not use

  rollingValues[++rollingIndex %= 50] = analogRead(A0);
  int rollingAverage = rootMeanSquare(rollingValues, 50);
  //update these numbers once we get the actual geometry!!!
  if(rollingAverage < 300) strip.fill(GREEN, 0, NUMPIXELS);
  else if(rollingAverage < 400) inputBasedGradient(strip, map(rollingAverage, 300, 400, 0, 255), NUMPIXELS);
  else flashStrip(strip, NUMPIXELS, RED, 100);
  strip.show();
  delay(100);
}