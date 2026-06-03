//
// Created by pawel on 02.06.2026.
//

#ifndef CMAKESFMLPROJECT_SETTINGS_H
#define CMAKESFMLPROJECT_SETTINGS_H


struct Settings {
    unsigned int WINDOW_WIDTH = 800;
    unsigned int WINDIW_HEIGHT = 600;

    float PARTICLE_SIZE = 5;

    unsigned int PARTICLE_NUMBER_WIDTH = static_cast<unsigned int>(WINDOW_WIDTH) / PARTICLE_SIZE;
    unsigned int PARTICLE_NUMBER_HEIGHT = static_cast<unsigned int>(WINDIW_HEIGHT) / PARTICLE_SIZE;
};


#endif //CMAKESFMLPROJECT_SETTINGS_H