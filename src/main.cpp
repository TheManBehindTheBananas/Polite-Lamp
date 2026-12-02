#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

void gradient(Adafruit_NeoPixel &strip, int pixelNumber);
void setColorFromNoise(Adafruit_NeoPixel &strip, int noiseValue, int pixelNumber);
void readNoiseandSetColor(Adafruit_NeoPixel &strip, int pixelNumber);
void updateRunningIndex(int &runningIndex, int incrementAmount, int max);

int maxArray(int arr[], int size);
int average(int arr[], int size);
int rootMeanSquare(int arr[], int size);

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
  noiseValue -= 100;//magic number here is to get it within the range of 0 to 255 agar agar. need to change once put inside the structure
  noiseValue = constrain(noiseValue, 0, 255);
  runningValues[runningIndex] = noiseValue;
  updateRunningIndex(runningIndex, 1, 50);
  //Serial.println(runningValues[runningIndex]);
  setColorFromNoise(strip, rootMeanSquare(runningValues, 50), NUMPIXELS);
  Serial.println(rootMeanSquare(runningValues, 50));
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

void updateRunningIndex(int &runningIndex, int incrementAmount, int max){
  //updates the running index for the running values array. If it reaches the max, it resets to 0
  runningIndex += incrementAmount;
  runningIndex %= max;
}

int maxArray(int arr[], int size){
  //returns the max value in an array of integers
  int max = arr[0];
  for(int i = 1; i<size; ++i){
    if(arr[i]>max) max = arr[i];
  }
  return max;
}

int average(int arr[], int size){
  //returns the average value in an array of integers
  int sum = arr[0];
  for(int i = 1; i<size; ++i){
    sum += arr[i];
  }
  return (sum/size);
}

int rootMeanSquare(int arr[], int size){
  //pretty freaking obvious
  long long sum = (long long)arr[0]*(long long)arr[0];
  for(int i = 1; i<size; ++i){
    sum += (long long)arr[i]*(long long)arr[i];
  }
  return sqrt(sum/(long long)size);
}