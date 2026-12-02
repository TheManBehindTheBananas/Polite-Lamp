#include "averaging.h"
#include <Arduino.h>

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