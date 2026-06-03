//
// Created by pawel on 03.06.2026.
//

#ifndef CMAKESFMLPROJECT_SIMULATIONIMAGE_H
#define CMAKESFMLPROJECT_SIMULATIONIMAGE_H
#include <SFML//Graphics.hpp>
#include <vector>
#include "../settings/Settings.h"


class SimulationImage : public sf::Drawable{
public:
    SimulationImage(const Settings& settings) :
    settings_(settings) {
        vertexArray_.setPrimitiveType(sf::PrimitiveType::Triangles);
        vertexArray_.resize(settings.particleNumberWidth() * settings_.particleNumberHeight() * 6);
    };
    void update(const std::vector<Particle>& grid_);
private:
    Settings settings_;
    sf::VertexArray vertexArray_;
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};


#endif //CMAKESFMLPROJECT_SIMULATIONIMAGE_H