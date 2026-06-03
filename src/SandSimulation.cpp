#include "SandSimulation.h"

#include <functional>
#include <random>

void SandSimulation::update() {
	grid_[settings_.PARTICLE_NUMBER_WIDTH/2] = Particle(ParticleType::Sand);

	static std::default_random_engine engine(std::random_device{}());
    static std::uniform_int_distribution<> dist(0, 1);

    for (int col = height_ - 2; col >= 0; --col) {
       for (int row = 0; row < width_; ++row) {

          int i = (width_ * col) + row;

          if (grid_[i].getType() == ParticleType::Sand) {
             bool b = dist(engine);

             if (i + width_ < width_ * height_) {

             	// falling directly down
                if (grid_[i + width_].getType() == ParticleType::Empty) {
                   grid_[i].setType(ParticleType::Empty);
                   grid_[i + width_].setType(ParticleType::Sand);
                }
                else {
                   if (b) {
                   	// b is a random boolean, for randomizing particle fall
                      if (row + 1 < width_ && grid_[i + width_ + 1].getType() == ParticleType::Empty) {
                         grid_[i].setType(ParticleType::Empty);
                         grid_[i + width_ + 1].setType(ParticleType::Sand);
                      } // falling to the left
                      else if (row - 1 >= 0 && grid_[i + width_ - 1].getType() == ParticleType::Empty) {
                         grid_[i].setType(ParticleType::Empty);
                         grid_[i + width_ - 1].setType(ParticleType::Sand);
                      }
                   } else {
                   		// falling to the left
                      if (row - 1 >= 0 && grid_[i + width_ - 1].getType() == ParticleType::Empty) {
                         grid_[i].setType(ParticleType::Empty);
                         grid_[i + width_ - 1].setType(ParticleType::Sand);
                      } // falling to the right
                      else if (row + 1 < width_ && grid_[i + width_ + 1].getType() == ParticleType::Empty) {
                         grid_[i].setType(ParticleType::Empty);
                         grid_[i + width_ + 1].setType(ParticleType::Sand);
                      }
                   }
                }
             }
          }
       }
    }

	// saving particles to vertexArray
	for (int col = 0; col < height_; ++col) {
		for (int row = 0; row < width_; ++row) {
			Particle particle = grid_[(width_*col)+row];

			const unsigned int index = ((width_*col)+row) * 6;

			const float x = static_cast<float>(row) * settings_.PARTICLE_SIZE;
			const float y = static_cast<float>(col) * settings_.PARTICLE_SIZE;
			const float size = settings_.PARTICLE_SIZE;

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

};

void SandSimulation::draw(sf::RenderTarget &target, sf::RenderStates states) const {
	target.draw(vertexArray_);
}