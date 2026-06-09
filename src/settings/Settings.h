#pragma once

#include "../simulation/Particle.h"

#ifndef CMAKESFMLPROJECT_SETTINGS_H
#define CMAKESFMLPROJECT_SETTINGS_H


struct Settings {
    unsigned int windowWidth = 800;
    unsigned int windowHeight = 600;
    unsigned int hoverRadius = 5;
    unsigned int particleSize = 2;
    bool drippingSand = false;

    unsigned int fps = 60;

    [[nodiscard]] unsigned int particleNumberWidth() const {return windowWidth / particleSize;}
    [[nodiscard]] unsigned int particleNumberHeight() const {return windowHeight / particleSize;}

    std::vector<ParticleType> brushTypes{ParticleType::Sand, ParticleType::Wood, ParticleType::Water, ParticleType::Gas,ParticleType::Fire};

    int iBrush = 0;

    ParticleType currentBrush = ParticleType::Sand;

    [[nodiscard]] ParticleType getBrushParticleType() const {return brushTypes[iBrush];}
    void nextBrush() {
        (++iBrush)%=brushTypes.size();
    }
};


#endif //CMAKESFMLPROJECT_SETTINGS_H