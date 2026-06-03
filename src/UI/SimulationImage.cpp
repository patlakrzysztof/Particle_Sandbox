//
// Created by pawel on 03.06.2026.
//

#include "SimulationImage.h"

// updating vertexArray
void SimulationImage::update(const std::vector<Particle>& grid_) {
    for (int row = 0; row < settings_.particleNumberHeight(); ++row) {
        for (int col = 0; col < settings_.particleNumberWidth(); ++col) {
            Particle particle = grid_[(settings_.particleNumberWidth()*row)+col];

            const unsigned int index = ((settings_.particleNumberWidth()*row)+col) * 6;

            const float x = static_cast<float>(col) * settings_.particleSize;
            const float y = static_cast<float>(row) * settings_.particleSize;
            const float size = settings_.particleSize;

            // traingle 1
            vertexArray_[index+0].position = sf::Vector2f(x, y); // upper left
            vertexArray_[index+1].position = sf::Vector2f(x + size, y); // upper right
            vertexArray_[index+2].position = sf::Vector2f(x + size, y + size); // lower right

            // traingle 2
            vertexArray_[index+3].position = sf::Vector2f(x + size, y + size); // lower right
            vertexArray_[index+4].position = sf::Vector2f(x, y + size); // lower left
            vertexArray_[index+5].position = sf::Vector2f(x, y); // upper left

            // coloring
            vertexArray_[index+0].color =
                vertexArray_[index+1].color =
                    vertexArray_[index+2].color =
                        vertexArray_[index+3].color =
                            vertexArray_[index+4].color =
                                vertexArray_[index+5].color = getParticleColor(particle.getType());
        }
    }
}

void SimulationImage::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(vertexArray_);
}
