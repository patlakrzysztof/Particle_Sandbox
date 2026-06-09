#ifndef CMAKESFMLPROJECT_SIMULATIONIMAGE_H
#define CMAKESFMLPROJECT_SIMULATIONIMAGE_H
#include <SFML//Graphics.hpp>
#include <vector>
#include "../settings/Settings.h"


class SimulationImage : public sf::Drawable{
public:
    SimulationImage(const Settings& settings) ;
    void update(const std::vector<Particle>& grid_);
private:
    Settings settings_;
    sf::VertexArray vertexArray_;
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};


#endif //CMAKESFMLPROJECT_SIMULATIONIMAGE_H