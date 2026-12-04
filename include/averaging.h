#ifndef AVERAGING_H 
#define AVERAGING_H 

class averages{
    public:
        static double maxArray(int arr[], int size);//takes the max in the array
        static double average(int arr[], int size);//takes the average of the array
        static double median(int arr[], int size);//takes the median of the array
        static double rootMeanSquare(int arr[], int size);//takes the root mean square of the array. Useful especially for this one because its still louder despite it going between large and small when you say stuff
    private:
        static void quicksort(int arr[], int low, int high);
};
#endif