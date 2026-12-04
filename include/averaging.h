#ifndef averaging.h 
#define averaging.h 

class averages{
    public:
        static int maxArray(int arr[], int size);//takes the max in the array
        static int average(int arr[], int size);//takes the average of the array
        static int median(int arr[], int size);//takes the median of the array
        static int rootMeanSquare(int arr[], int size);//takes the root mean square of the array. Useful especially for this one because its still louder despite it going between large and small when you say stuff
    private:
        static void quicksort(int arr[], int low, int high);
};
#endif