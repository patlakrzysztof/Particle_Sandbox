//
// Created by pawel on 02.06.2026.
//
#pragma once

#include "Particle.h"

#ifndef CMAKESFMLPROJECT_SETTINGS_H
#define CMAKESFMLPROJECT_SETTINGS_H


struct Settings {
    unsigned int WINDOW_WIDTH = 800;
    unsigned int WINDOW_HEIGHT = 600;

    unsigned int HOVER_BLOCK_RADIUS = 5;

    float PARTICLE_SIZE = 5;

    unsigned int PARTICLE_NUMBER_WIDTH = static_cast<unsigned int>(WINDOW_WIDTH) / PARTICLE_SIZE;
    unsigned int PARTICLE_NUMBER_HEIGHT = static_cast<unsigned int>(WINDOW_HEIGHT) / PARTICLE_SIZE;

    std::vector<ParticleType> brushTypes{ParticleType::Sand, ParticleType::Wood};
    int iBrush = 0;

};


#endif //CMAKESFMLPROJECT_SETTINGS_H