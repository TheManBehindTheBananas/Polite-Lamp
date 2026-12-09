#pragma once

template<int SIZE, int SCALE>
class RollingAverage{
    public:
        double createRollingAverage(double loudness, char averageType){
            rollingValues[++rollingIndex %=SIZE] = (loudness*SCALE+0.5);
            switch(averageType){
                case 'm': return averages::average(rollingValues, SIZE);
                case 'M': return averages::maxArray(rollingValues, SIZE);
                case 'z': return averages::median(rollingValues, SIZE);
                default: return averages::rootMeanSquare(rollingValues, SIZE); //i lied! rms is actually the default. pray i dont lie further
            }
        }
    private:
        int rollingValues[SIZE] = {0};
        int rollingIndex = -1;//note:first run starts from 0 this way because ++ ykykykyk
};

namespace averages{
    double maxArray(int arr[], int size);//takes the max in the array
    double average(int arr[], int size);//takes the average of the array
    double median(int arr[], int size);//takes the median of the array
    double rootMeanSquare(int arr[], int size);//takes the root mean square of the array. Useful especially for this one because its still louder despite it going between large and small when you say stuff
};