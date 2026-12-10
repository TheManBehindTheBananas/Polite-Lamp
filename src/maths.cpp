#include "maths.h"
#include <Arduino.h>

namespace averages{
  namespace{
    void quicksort(int arr[], int low, int high){
      if (low<high){
        int pivot = arr[high], i = low-1;
        for(int j = low; j<high; ++j){
          if(arr[j] < pivot){
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
          }
        }
        arr[high] = arr[i+1];
        arr[i+1] = pivot;
        quicksort(arr, low, i);
        quicksort(arr, i+2, high);
      }
    }
  }
  double maxArray(int arr[], int size){
    //returns the max value in an array of integers
    if (size<=0) return 0;
    int max = arr[0];
    for(int i = 1; i<size; ++i){
      if(arr[i]>max) max = arr[i];
    }
    return max;
  }

  double average(int arr[], int size){
    //returns the average value in an array of integers
    if (size<=0) return 0;
    long long sum = arr[0];
    for(int i = 1; i<size; ++i){
      sum += arr[i];
    }
    return ((double)sum/size);
  }

  double median(int arr[], int size){
    //returns the median value in an array of integers. 
    if (size<=0) return 0;
    int copy[size];
    for (int i = 0; i< size; ++i) copy[i] = arr[i];
    quicksort(copy, 0, size-1);
    if (size%2==0) return (((double)copy[size/2-1]+(double)copy[size/2])/2);
    else return copy[size/2];
  }

  double rootMeanSquare(int arr[], int size){
    //pretty freaking obvious
    if (size<=0) return 0;
    long long sum = (long long)arr[0]*(long long)arr[0];
    for(int i = 1; i<size; ++i){
      sum += (long long)arr[i]*(long long)arr[i];
    }
    return sqrt((double)sum/size);
  }

  double miniest(int arr[]){
    int smallest = arr[0];
    for(int i = 0; i<(sizeof(arr)/sizeof(arr[0])); ++i){
      if (arr[i]<smallest) smallest = arr[i];
    }
    return smallest;
  }
  double dorito(int arr[]){
    //dorito wants it with the following properties:
    //1) sudden loud noises does not turn it red
    //2)stays red even if you pause for a bit
    //3)you have to stay quiet for 5 seconds afterwards for it to work
    //dorito wants each value to be Welsch / Leclerc and then summed up? i will attempt as such
    
  }
}