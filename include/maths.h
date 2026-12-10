#pragma once

enum class AverageType {Mean, Max, Median, RMS, Miniest};

namespace averages{
    double maxArray(int arr[], int size);//takes the max in the array
    double average(int arr[], int size);//takes the average of the array
    double median(int arr[], int size);//takes the median of the array
    double rootMeanSquare(int arr[], int size);//takes the root mean square of the array. Useful especially for this one because its still louder despite it going between large and small when you say stuff
    double miniest(int arr[]);
};

template<int SIZE, int SCALE>
class RollingAverage{
    public:
        double createRollingAverage(double loudness, AverageType averageType){
            rollingValues[++rollingIndex %=SIZE] = (loudness*SCALE+0.5);
            switch(averageType){
                case AverageType::Mean: return averages::average(rollingValues, SIZE);
                case AverageType::Max: return averages::maxArray(rollingValues, SIZE);
                case AverageType::Median: return averages::median(rollingValues, SIZE);
                case AverageType::RMS: return averages::rootMeanSquare(rollingValues, SIZE);
                case AverageType::Miniest: return averages::miniest(rollingValues);
            }
            return averages::rootMeanSquare(rollingValues, SIZE);//who wouldnt want root mean square? lunatics thats who
        }
    private:
        int rollingValues[SIZE] = {0};
        int rollingIndex = -1;//note:first run starts from 0 this way because ++ ykykykyk
};