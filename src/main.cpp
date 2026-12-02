#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

void gradient(Adafruit_NeoPixel &strip, int pixelNumber);
void setColorFromNoise(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber);
void readNoiseandSetColor(Adafruit_NeoPixel &strip, int pixelNumber);
int maxArray(int arr[], int size);

int PIN = 13;
int NUMPIXELS = 12;
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
int runningValues[50] = {0};//at 10 reads/second this is the last 5 seconds
int runningIndex = 0;

void setup() {
  strip.begin(); // Initialize the NeoPixel library
  strip.show();  // Turn off all LEDs initially
  Serial.begin(9600);
}

void loop() {
  int noiseValue = analogRead(A0);  
  noiseValue -= 300;//magic number here is to get it within the range of 0 to 255 agar agar. need to change once put inside the structure
  noiseValue = constrain(noiseValue, 0, 255);
  runningValues[runningIndex] = noiseValue;
  runningIndex++;
  if(runningIndex >= 50) {
    runningIndex = 0;
  }
  setColorFromNoise(strip, maxArray(runningValues, 50), NUMPIXELS);
  
  Serial.println(runningValues[0]);
  
  delay(100);
}

void readNoiseandSetColor(Adafruit_NeoPixel &strip, int pixelNumber){
  //reads the noise value from the analog pin and sets the color of the strip based on that value
  int noiseValue = analogRead(A0);  
  noiseValue -= 300;//magic number here is to get it within the range of 0 to 255 agar agar. need to change once put inside the structure
  noiseValue = constrain(noiseValue, 0, 255);
  setColorFromNoise(strip, noiseValue, NUMPIXELS);
  Serial.println(noiseValue);
  delay(100);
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

int maxArray(int arr[], int size){
  //returns the max value in an array of integers
  int max = arr[0];
  for(int i = 1; i<size; ++i){
    if(arr[i]>max) max = arr[i];
  }
  return max;
}