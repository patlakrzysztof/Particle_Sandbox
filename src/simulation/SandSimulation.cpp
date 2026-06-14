#include "SandSimulation.h"

#include <functional>
#include <random>

#include "../utils/Utils.h"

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

	if (settings_.drippingSand) {
		newGrid_[width_/2] = Particle(ParticleType::Sand);
	}

	// random order of columns (prevent gas and water to prefer right side)
	std::vector<int> cols(width_);
	std::iota(cols.begin(), cols.end(), 0); //makes a col vector
	std::shuffle(cols.begin(), cols.end(), engine_);

	// moving particles
	for (int row = height_-1; row >= 0 ; --row) {
		for (int col:cols) {
			int i = Utils::convertFrom2DToLinear(row,col);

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
				case ParticleType::Fire:
					updateFire(row,col);
					break;
				default:
					break;
			}
		}
	}

	std::swap(grid_, newGrid_);
}

bool SandSimulation::canMoveTo(int index) {
	return (grid_[index].getType() == ParticleType::Empty ||
				grid_[index].getType() == ParticleType::Hovered);
}

bool SandSimulation::canMoveToSand(int index) {
	return (newGrid_[index].getType() == ParticleType::Empty ||
			newGrid_[index].getType() == ParticleType::Hovered ||
			newGrid_[index].getType() == ParticleType::Water);
}

bool SandSimulation::canMoveToGas(int row, int col) {
	return (Utils::inBounds(row, col) &&
			(grid_[Utils::convertFrom2DToLinear(row, col)].getType() == ParticleType::Empty ||
			 grid_[Utils::convertFrom2DToLinear(row, col)].getType() == ParticleType::Hovered) &&
			(newGrid_[Utils::convertFrom2DToLinear(row, col)].getType() == ParticleType::Empty ||
			newGrid_[Utils::convertFrom2DToLinear(row, col)].getType() == ParticleType::Hovered));
}

bool SandSimulation::canMoveToWater(int index) {
	return (grid_[index].getType() == ParticleType::Empty ||
				grid_[index].getType() == ParticleType::Hovered) &&
		   (newGrid_[index].getType() == ParticleType::Empty ||
			 newGrid_[index].getType() == ParticleType::Hovered);
}


void SandSimulation::updateSand(int row, int col) {
	int i = Utils::convertFrom2DToLinear(row,col);
	bool b = dist_(engine_);

	if (i + width_ < width_ * height_) {
		// falling directly down
		if (canMoveToSand(i+width_)) {
			// switches with water
			if (newGrid_[i + width_].getType()==ParticleType::Water) {
				newGrid_[i].setType(ParticleType::Water);
				newGrid_[i + width_].setType(ParticleType::Sand);
			}else {
				newGrid_[i].setType(ParticleType::Empty);
				newGrid_[i + width_].setType(ParticleType::Sand);
			}
		}
		else if (grid_[i + width_].getType() == ParticleType::Gas) {
			newGrid_[i].setType(ParticleType::Gas);
			newGrid_[i + width_].setType(ParticleType::Sand);
		}
		else {
			if (b) {
				// b is a random boolean, for randomizing particle fall
				if (col + 1 < width_ && canMoveToSand(i+width_+1)) {
					// switches with water
					if (newGrid_[i + width_+1].getType()==ParticleType::Water) {
						newGrid_[i].setType(ParticleType::Water);
						newGrid_[i + width_+1].setType(ParticleType::Sand);
					}else {
						newGrid_[i].setType(ParticleType::Empty);
						newGrid_[i + width_+1].setType(ParticleType::Sand);
					}
				} // falling to the left
				else if (col - 1 >= 0 && canMoveToSand(i+width_-1)) {
					// switches with water
					if (newGrid_[i + width_-1].getType()==ParticleType::Water) {
						newGrid_[i].setType(ParticleType::Water);
						newGrid_[i + width_-1].setType(ParticleType::Sand);
					}else {
						newGrid_[i].setType(ParticleType::Empty);
						newGrid_[i + width_-1].setType(ParticleType::Sand);
					}
				}
			} else {
				// falling to the left
				if (col - 1 >= 0 && canMoveToSand(i+width_-1)) {
					// switches with water
					if (newGrid_[i + width_-1].getType()==ParticleType::Water) {
						newGrid_[i].setType(ParticleType::Water);
						newGrid_[i + width_-1].setType(ParticleType::Sand);
					}else {
						newGrid_[i].setType(ParticleType::Empty);
						newGrid_[i + width_-1].setType(ParticleType::Sand);
					}
				} // falling to the right
				else if (col + 1 < width_ && canMoveToSand(i+width_+1)) {
					// switches with water
					if (newGrid_[i + width_+1].getType()==ParticleType::Water) {
						newGrid_[i].setType(ParticleType::Water);
						newGrid_[i + width_+1].setType(ParticleType::Sand);
					}else {
						newGrid_[i].setType(ParticleType::Empty);
						newGrid_[i + width_+1].setType(ParticleType::Sand);
					}
				}
			}
		}
	}
}

void SandSimulation::updateWood(int row, int col) {
	int i = Utils::convertFrom2DToLinear(row,col);

	std::vector<sf::Vector2i> moves{
		sf::Vector2i(row-1, col),
		sf::Vector2i(row-1, col+1),
		sf::Vector2i(row-1, col-1),
		sf::Vector2i(row+1, col),
		sf::Vector2i(row+1, col+1),
		sf::Vector2i(row+1, col-1),
		sf::Vector2i(row, col+1),
		sf::Vector2i(row, col-1)};

	//if particle of fire is by side than change to fire
	std::erase_if(moves, [this](const sf::Vector2i& pos) {
		return !(isInside(pos.y, pos.x) && (grid_[Utils::convertFrom2DToLinear(pos.x,pos.y)].getType()==ParticleType::Fire));
	});

	if (!moves.empty()) {
		newGrid_[i].setType(ParticleType::Fire);
		return;
	}
}

void SandSimulation::updateWater(int row, int col) {
	int i = Utils::convertFrom2DToLinear(row,col);
	bool b = dist_(engine_);

	// max flow to the side
	const int maxFlow = 5;
	const int water_velocity = 3;

	if (i + width_ < width_ * height_) {
		// falling directly down
		if (canMoveToWater(i+width_)) {
			// we travel as far as we can but < water_velocity
			int move_i = 0;
			while ((move_i+1) <= water_velocity && i + width_ * (move_i+1) < width_ * height_  && canMoveToWater(i+width_*(move_i+1))) {
				move_i++;
			}
			if (move_i == 0) return;
			newGrid_[i].setType(ParticleType::Empty);
			newGrid_[i + width_*move_i].setType(ParticleType::Water);
		}else if (grid_[i + width_].getType() == ParticleType::Gas) {
			// changes to empty so that gas can move self (we have a little decrease in gas but that's okay)
			newGrid_[i].setType(ParticleType::Empty);
			newGrid_[i + width_].setType(ParticleType::Water);
		}
		else if ((col + 1 < width_ && canMoveToWater(i+width_+1)) || (col - 1 >= 0 && canMoveToWater(i+width_-1))) {
			//falling to the side if empty place somewhere
			if (b) {
				// b is a random boolean, for randomizing particle fall
				if (col + 1 < width_ && canMoveToWater(i+width_+1)) {
					if (newGrid_[i + width_ + 1].getType()==ParticleType::Hovered || grid_[i+width_ + 1].getType()==ParticleType::Hovered) {
						newGrid_[i+width_+1].setType(ParticleType::Water);
					}else {
						std::swap(newGrid_[i], newGrid_[i + width_ + 1]);
					}
				} // falling to the left
				else if (col - 1 >= 0 && canMoveToWater(i+width_-1)) {
					if (newGrid_[i + width_ - 1].getType()==ParticleType::Hovered || grid_[i+width_ - 1].getType()==ParticleType::Hovered) {
						newGrid_[i+width_-1].setType(ParticleType::Water);
					}else {
						std::swap(newGrid_[i], newGrid_[i + width_ - 1]);
					}
				}
			} else {
				// falling to the left
				if (col - 1 >= 0 && canMoveToWater(i+width_-1)) {
					newGrid_[i].setType(ParticleType::Empty);
					newGrid_[i + width_ - 1].setType(ParticleType::Water);
				} // falling to the right
				else if (col + 1 < width_ && canMoveToWater(i+width_+1)) {
					newGrid_[i].setType(ParticleType::Empty);
					newGrid_[i + width_ + 1].setType(ParticleType::Water);
				}
			}
		}else {
			//particle has solid ground now
			if (b) {
				// b is a random boolean, for randomizing particle direction
				// moving to the right
				int target = -1;
				// finding max free spot to the right
				for (int step = 1; step <= maxFlow && col + step < width_; step++) {
					if (canMoveToWater(i + step)) target = i + step;
					else break;
				}
				if (target != -1) {
					newGrid_[i].setType(ParticleType::Empty);
					newGrid_[target].setType(ParticleType::Water);
				} // moving to the left
				else if (col - 1 >= 0 && canMoveToWater(i-1)) {
					newGrid_[i].setType(ParticleType::Empty);
					newGrid_[i - 1].setType(ParticleType::Water);
				}
			} else {
				// moving to the left
				// finding max free spot to the left
				int target = -1;
				for (int step = 1; step <= maxFlow && col - step >= 0; step++) {
					if (canMoveToWater(i - step)) target = i - step;
					else break;
				}
				if (target != -1) {
					newGrid_[i].setType(ParticleType::Empty);
					newGrid_[target].setType(ParticleType::Water);
				} // moving to the right
				else if (col + 1 < width_ && canMoveToWater(i+1)) {
					newGrid_[i].setType(ParticleType::Empty);
					newGrid_[i + 1].setType(ParticleType::Water);
				}
			}
		}
	}
}

void SandSimulation::updateGas(int row, int col) {

	int curr = Utils::convertFrom2DToLinear(row, col);

	std::vector<sf::Vector2i> moves{
		sf::Vector2i(row-1, col),
		sf::Vector2i(row-1, col+1),
		sf::Vector2i(row-1, col-1),
		sf::Vector2i(row, col-1),
		sf::Vector2i(row, col+1)};

	std::erase_if(moves, [this](const sf::Vector2i& pos) {
		return !canMoveToGas(pos.x,pos.y);
	});

	if (moves.empty())
		return;

	const sf::Vector2i choosen = moves[Utils::random(0, moves.size()-1)];
	const int i = Utils::convertFrom2DToLinear(choosen.x, choosen.y);

	newGrid_[curr].setType(ParticleType::Empty);
	newGrid_[i].setType(ParticleType::Gas);
};

void SandSimulation::updateFire(int row, int col) {
	int curr = Utils::convertFrom2DToLinear(row, col);

	std::vector<sf::Vector2i> moves{
		sf::Vector2i(row+1, col),
		sf::Vector2i(row+1, col+1),
		sf::Vector2i(row+1, col-1),
		sf::Vector2i(row, col-1),
		sf::Vector2i(row, col+1)};

	std::erase_if(moves, [this](const sf::Vector2i& pos) {
		return !isInside(pos.y, pos.x);
	});

	const sf::Vector2i choosen = moves[Utils::random(0, moves.size()-1)];
	const int i = Utils::convertFrom2DToLinear(choosen.x, choosen.y);

	// logic of hissing and making gas with water
	if (grid_[i].getType()==ParticleType::Water) {
		newGrid_[curr].setType(ParticleType::Gas);
		return;
	}

	newGrid_[curr].setType(ParticleType::Empty);

	// burning wood
	if (grid_[i].getType()==ParticleType::Wood) {
		newGrid_[i].setType(ParticleType::Fire);
		return;
	}

	// particle dissapears on contact
	if (grid_[i].getType()!=ParticleType::Empty && grid_[i].getType()!=ParticleType::Hovered) {
		return;
	}

	// particle falls down
	newGrid_[i].setType(ParticleType::Fire);
}
