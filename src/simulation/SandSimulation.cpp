#include "SandSimulation.h"

#include <functional>
#include <random>

#include "../utils/Converter.h"

bool SandSimulation::isInside(const int x, const int y) const {
	if (0 <= x && x < settings_.particleNumberWidth() && 0 <= y && y < settings_.particleNumberHeight())
		return true;
	return false;
}

void SandSimulation::clear() {
	for (int i=0; i<width_*height_; i++) {
		grid_[i].setType(ParticleType::Empty);
	}
}

void SandSimulation::update() {
	newGrid_ = grid_;

	newGrid_[width_/2] = Particle(ParticleType::Sand);

	// moving particles
	for (int row = height_-1; row >= 0 ; --row) {
		for (int col = 0; col < width_; ++col) {
			int i = Converter::convertFrom2DToLinear(row,col);

			switch (grid_[i].getType()) {
				case ParticleType::Sand:
					updateSand(row, col);
					break;
				case ParticleType::Wood:
					updateWood(row, col);
					break;
				case ParticleType::Water:
					updateWater(row, col);
					break;
				case ParticleType::Gas:
					updateGas(row, col);
					break;
				default:
					break;
			}
		}
	}
	grid_ = newGrid_;
}

void SandSimulation::updateSand(int row, int col) {
	int i = Converter::convertFrom2DToLinear(row,col);
	bool b = dist_(engine_);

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

void SandSimulation::updateWood(int row, int col) {
}

void SandSimulation::updateWater(int row, int col) {
	int i = Converter::convertFrom2DToLinear(row,col);
	bool b = dist_(engine_);

	if (i + width_ < width_ * height_) {

	   // falling directly down
	   if (grid_[i + width_].getType() == ParticleType::Empty || grid_[i + width_].getType() == ParticleType::Hovered) {
	      grid_[i].setType(ParticleType::Empty);
	      grid_[i + width_].setType(ParticleType::Water);
	   } else {
	       //particle has solid ground now
	       if (b) {
	           // b is a random boolean, for randomizing particle direction
	           if (col + 1 < width_ && grid_[i + 1].getType() == ParticleType::Empty || grid_[i + 1].getType() == ParticleType::Hovered) {
	               grid_[i].setType(ParticleType::Empty);
	               grid_[i + 1].setType(ParticleType::Water);
	           } // falling to the left
	           else if (col - 1 >= 0 && grid_[i - 1].getType() == ParticleType::Empty || grid_[i - 1].getType() == ParticleType::Hovered) {
	               grid_[i].setType(ParticleType::Empty);
	               grid_[i - 1].setType(ParticleType::Water);
	           }
	       } else {
	           // falling to the left
	           if (col - 1 >= 0 && grid_[i - 1].getType() == ParticleType::Empty || grid_[i - 1].getType() == ParticleType::Hovered) {
	               grid_[i].setType(ParticleType::Empty);
	               grid_[i - 1].setType(ParticleType::Water);
	           } // falling to the right
	           else if (col + 1 < width_ && grid_[i + 1].getType() == ParticleType::Empty || grid_[i + 1].getType() == ParticleType::Hovered) {
	               grid_[i].setType(ParticleType::Empty);
	               grid_[i + 1].setType(ParticleType::Water);
	           }
	       }
	   }
	}
}

void SandSimulation::updateGas(int row, int col) {
};
