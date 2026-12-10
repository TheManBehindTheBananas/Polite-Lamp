This is the code for the polite lamp project i made in december. the idea of the polite lamp is that it detects when the people near it are speaking too loudly, and then changes light accordingly to shame the people for doing this. currently, it is white, but gradients to yellow and then red as the noise level increases.
**Notes**
* This code was meant for an Arduino Uno, and may not work on anything else
* The code for the arduino is all in include/ and src/
* dataCollection contains several python scripts to calibrate the threshold
* all settings are at the top of main.cpp
* If anything is weird, its partially becasue i suck and partially because i dont have access to the standard library