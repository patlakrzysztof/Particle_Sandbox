//
// Created by pawel on 02.06.2026.
//

#ifndef CMAKESFMLPROJECT_SETTINGS_H
#define CMAKESFMLPROJECT_SETTINGS_H


struct Settings {
    const unsigned int WIDTH = 800;
    const unsigned int HEIGHT = 600;

    const float PARTICLE_SIZE = 5;

    const unsigned int PARTICLE_NUMBER_WIDTH = static_cast<unsigned int>(WIDTH) / PARTICLE_SIZE;
    const unsigned int PARTICLE_NUMBER_HEIGHT = static_cast<unsigned int>(HEIGHT) / PARTICLE_SIZE;
};


#endif //CMAKESFMLPROJECT_SETTINGS_H