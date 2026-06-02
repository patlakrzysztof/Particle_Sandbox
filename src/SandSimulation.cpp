#include "SandSimulation.h"

#include <functional>
#include <random>


void SandSimulation::update() {

	// moving particles
	for (int i = 0;i < width_ * height_;i++) {
		auto gen = std::bind(std::uniform_int_distribution<>(0,1),std::default_random_engine());
		bool b = gen();

		//moving sand
		if (grid_[i].getType() == ParticleType::Sand) {
			if (i+width_ < width_*height_) {
				//falling directly down
				if (grid_[i+width_].getType() == ParticleType::Empty) {
					grid_[i].setType(ParticleType::Empty);
					grid_[i+width_].setType(ParticleType::Sand);
				}
				else {
					// b is a random boolean, for randomizing particle fall
					if (b) {
						// falling to the right
						if (i+width_+1 < width_*height_ && grid_[i+width_+1].getType() == ParticleType::Empty) {
							grid_[i].setType(ParticleType::Empty);
							grid_[i+width_+1].setType(ParticleType::Sand);
						}
						// falling to the left
						else if (i+width_-1 < width_*height_ && grid_[i+width_-1].getType() == ParticleType::Empty) {
							grid_[i].setType(ParticleType::Empty);
							grid_[i+width_-1].setType(ParticleType::Sand);
						}
					} else {
						// falling to the left
						if (i+width_-1 < width_*height_ && grid_[i+width_-1].getType() == ParticleType::Empty) {
							grid_[i].setType(ParticleType::Empty);
							grid_[i+width_-1].setType(ParticleType::Sand);
						}
						// falling to the right
						else if (i+width_+1 < width_*height_ && grid_[i+width_+1].getType() == ParticleType::Empty) {
							grid_[i].setType(ParticleType::Empty);
							grid_[i+width_+1].setType(ParticleType::Sand);
						}
					}
				}
			}
		}
	}
};