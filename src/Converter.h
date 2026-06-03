//
// Created by krzpa on 3.06.2026.
//

#ifndef CMAKESFMLPROJECT_CONVERTER_H
#define CMAKESFMLPROJECT_CONVERTER_H
#include "Settings.h"
#include <iostream>


class Converter {
public:
    static void setSettings(const Settings& settings) {
        settings_=settings;
    }
    static int convertFrom2DToLinear(int row, int col) { return row+col*settings_.particleNumberWidth();}
    static int convertFromWindowSize2DToLinear(int row, int col) { return (row/settings_.particleSize)+(col/settings_.particleSize)*settings_.particleNumberWidth();}

private:
    inline static Settings settings_;
};


#endif //CMAKESFMLPROJECT_CONVERTER_H