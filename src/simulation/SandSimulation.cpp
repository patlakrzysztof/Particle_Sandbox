#include "SandSimulation.h"

#include <functional>
#include <random>

#include "../utils/Converter.h"

bool SandSimulation::isInside(const int x, const int y) const {
	if (0 <= x && x < settings_.particleNumberWidth() && 0 <= y && y < settings_.particleNumberHeight())
		return true;
	return false;
}

void SandSimulation::update() {
	newGrid_ = grid_;

	newGrid_[width_/2] = Particle(ParticleType::Sand);

	newGrid_[Converter::convertFrom2DToLinear(height_/2,width_/2)] = Particle(ParticleType::Wood);
	newGrid_[Converter::convertFrom2DToLinear(height_/2,width_/2+1)] = Particle(ParticleType::Wood);
	newGrid_[Converter::convertFrom2DToLinear(height_/2,width_/2-1)] = Particle(ParticleType::Wood);


	static std::default_random_engine engine(std::random_device{}());
    static std::uniform_int_distribution<> dist(0, 1);


	// moving particles
    for (int row = height_-1; row >= 0 ; --row) {
       for (int col = 0; col < width_; ++col) {

          int i = Converter::convertFrom2DToLinear(row,col);

          if (grid_[i].getType() == ParticleType::Sand) {
             bool b = dist(engine);

             if (i + width_ < width_ * height_) {

             	// falling directly down
                if (grid_[i + width_].getType() == ParticleType::Empty || grid_[i + width_].getType() == ParticleType::Hovered) {
                   newGrid_[i].setType(ParticleType::Empty);
                   newGrid_[i + width_].setType(ParticleType::Sand);
                }
                else {
                   if (b) {
                   	// b is a random boolean, for randomizing particle fall
                      if (col + 1 < width_ && grid_[i + width_ + 1].getType() == ParticleType::Empty || grid_[i + width_ + 1].getType() == ParticleType::Hovered) {
                         newGrid_[i].setType(ParticleType::Empty);
                         newGrid_[i + width_ + 1].setType(ParticleType::Sand);
                      } // falling to the left
                      else if (col - 1 >= 0 && grid_[i + width_ - 1].getType() == ParticleType::Empty || grid_[i + width_ - 1].getType() == ParticleType::Hovered) {
                         newGrid_[i].setType(ParticleType::Empty);
                         newGrid_[i + width_ - 1].setType(ParticleType::Sand);
                      }
                   } else {
                   		// falling to the left
                      if (col - 1 >= 0 && grid_[i + width_ - 1].getType() == ParticleType::Empty || grid_[i + width_ - 1].getType() == ParticleType::Hovered) {
                         newGrid_[i].setType(ParticleType::Empty);
                         newGrid_[i + width_ - 1].setType(ParticleType::Sand);
                      } // falling to the right
                      else if (col + 1 < width_ && grid_[i + width_ + 1].getType() == ParticleType::Empty || grid_[i + width_ + 1].getType() == ParticleType::Hovered) {
                         newGrid_[i].setType(ParticleType::Empty);
                         newGrid_[i + width_ + 1].setType(ParticleType::Sand);
                      }
                   }
                }
             }
          }
       }
    }

	grid_ = newGrid_;

	// saving particles to vertexArray
	// for (int row = 0; row < height_; ++row) {
	// 	for (int col = 0; col < width_; ++col) {
	// 		Particle particle = grid_[(width_*row)+col];
	//
	// 		const unsigned int index = ((width_*row)+col) * 6;
	//
	// 		const float x = static_cast<float>(col) * settings_.particleSize;
	// 		const float y = static_cast<float>(row) * settings_.particleSize;
	// 		const float size = settings_.particleSize;
	//
	// 		// traingle 1
	// 		vertexArray_[index+0].position = sf::Vector2f(x, y); // upper left
	// 		vertexArray_[index+1].position = sf::Vector2f(x + size, y); // upper right
	// 		vertexArray_[index+2].position = sf::Vector2f(x + size, y + size); // lower right
	//
	// 		// traingle 2
	// 		vertexArray_[index+3].position = sf::Vector2f(x + size, y + size); // lower right
	// 		vertexArray_[index+4].position = sf::Vector2f(x, y + size); // lower left
	// 		vertexArray_[index+5].position = sf::Vector2f(x, y); // upper left
	//
	// 		// coloring
	// 		vertexArray_[index+0].color =
	// 			vertexArray_[index+1].color =
	// 				vertexArray_[index+2].color =
	// 					vertexArray_[index+3].color =
	// 						vertexArray_[index+4].color =
	// 							vertexArray_[index+5].color = getParticleColor(particle.getType());
	// 	}
	// }

};

// void SandSimulation::draw(sf::RenderTarget &target, sf::RenderStates states) const {
// 	target.draw(vertexArray_);
// }