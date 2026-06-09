#include "SimulationImage.h"

// we inicialize positions
SimulationImage::SimulationImage(const Settings& settings) : settings_(settings) {
    vertexArray_.setPrimitiveType(sf::PrimitiveType::Triangles);
    vertexArray_.resize(settings.particleNumberWidth() * settings_.particleNumberHeight() * 6);

    const int width = settings_.particleNumberWidth();
    const int height = settings_.particleNumberHeight();
    const float size = settings_.particleSize;

    #pragma omp parallel for // automaticly creates threads and splits work bettwen them
        for (int row = 0; row < height; ++row) {
            for (int col = 0; col < width; ++col) {

                auto* vertices = &vertexArray_[(row * width + col) * 6];

                const float x = col * size;
                const float y = row * size;

                auto color = getParticleColor(ParticleType::Empty);

                vertices[0] = {{x, y}, color};
                vertices[1] = {{x + size, y}, color};
                vertices[2] = {{x + size, y + size}, color};
                vertices[3] = {{x + size, y + size}, color};
                vertices[4] = {{x, y + size}, color};
                vertices[5] = {{x, y}, color};
            }
        }
}

// updating vertexArray
// now we only change colors
void SimulationImage::update(const std::vector<Particle>& grid_) {
    #pragma omp parallel for schedule(static) // automaticly creates threads and splits work bettwen them
        for (int i = 0; i < grid_.size(); ++i)
        {
            auto color = getParticleColor(grid_[i].getType());
            auto* vertices = &vertexArray_[i * 6];

            for (int j = 0; j < 6; ++j)
                vertices[j].color = color;
        }
}

void SimulationImage::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(vertexArray_);
}
