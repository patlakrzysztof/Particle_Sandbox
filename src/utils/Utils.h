//
// Created by krzpa on 3.06.2026.
//

#ifndef CMAKESFMLPROJECT_CONVERTER_H
#define CMAKESFMLPROJECT_CONVERTER_H
#include "../settings/Settings.h"
#include <iostream>
#include <random>

// zmiana z nazwy converter na utils
class Utils {
public:
    static void setSettings(const Settings& settings) {
        settings_=settings;
    }
    static int convertFrom2DToLinear(const int row, const int col) { return col+row*settings_.particleNumberWidth();}
    static int convertFromWindowSize2DToLinear(const int row, const int col) { return (col/settings_.particleSize)+(row/settings_.particleSize)*settings_.particleNumberWidth();}

    static bool inBounds(const int row, const int col) { return (row >= 0 && row < settings_.particleNumberHeight()) && (col >= 0 && col < settings_.particleNumberWidth());}

    static int random(const int a, const int b);

private:
    inline static Settings settings_;
};


#endif //CMAKESFMLPROJECT_CONVERTER_H