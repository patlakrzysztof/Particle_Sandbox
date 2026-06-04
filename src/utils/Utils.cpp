//
// Created by krzpa on 3.06.2026.
//

#include "Utils.h"

int Utils::random(const int a, const int b) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> distrib(a, b);

    return distrib(gen);
}
