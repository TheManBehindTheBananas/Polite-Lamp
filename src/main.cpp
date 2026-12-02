#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

int myFunction(int, int);
void gradient(Adafruit_NeoPixel strip, int pixelNumber);
void setColorFromNoise(Adafruit_NeoPixel strip, int noiseValue, int pixelNumber);

int PIN = 13;
int NUMPIXELS = 12;
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin(); // Initialize the NeoPixel library
  strip.show();  // Turn off all LEDs initially
  Serial.begin(9600);
}

void loop() {
  gradient(strip, NUMPIXELS);
  delay(1000);
}

void readNoiseandSetColor(Adafruit_NeoPixel strip, int pixelNumber){
  //reads the noise value from the analog pin and sets the color of the strip based on that value
  //chatgpts!
  int noiseValue = analogRead(A0);
  noiseValue = map(noiseValue, 0, 1023, 0, 255); //map the noise value to a range of 0-255
  setColorFromNoise(strip, noiseValue, pixelNumber);
    
  int result = analogRead(A0);
  result -= 222.5;//magic number here is to get it within the range of 0 to 255 agar agar. need to change once put inside the structure
  result = constrain(result, 0, 255);
  setColorFromNoise(strip, result, NUMPIXELS);
  Serial.println(result);
  delay(100);
}

void gradient(Adafruit_NeoPixel strip, int pixelNumber){
  //continuous gradient from green to red
    for(int i = 0; i<=255; i++){
      strip.fill(strip.Color(i, 255-i, 0), 0, pixelNumber);
      strip.show();
      delay(10);
  }
}

void setColorFromNoise(Adafruit_NeoPixel strip, int noiseValue, int pixelNumber){
  //sets the color of the strip based on a noise value. Noisevalue has to be constrained between 0 and 255
  strip.fill(strip.Color(noiseValue, 255-noiseValue, 0), 0, pixelNumber);
  strip.show();
}