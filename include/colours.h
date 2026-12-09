#pragma once
#include <Adafruit_NeoPixel.h>

constexpr uint32_t rgb(uint8_t r, uint8_t g, uint8_t b){return ((uint32_t)r<<16 | (uint32_t)g<<8 | b);}

constexpr uint32_t RED = rgb(255, 0, 0);
constexpr uint32_t GREEN = rgb(0, 67, 0);
constexpr uint32_t BLUE = rgb(0, 0, 255);
constexpr uint32_t YELLOW = rgb(175, 175, 0);
constexpr uint32_t PURPLE = rgb(255, 0, 255);
constexpr uint32_t WHITE = rgb(67,67,67);//make it softer colour when normal! so it oesnt disturb+people less used to it