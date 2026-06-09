#pragma once

#include <vector>
#include "Particle.h"
#include "../settings/Settings.h"
#include <random>

class SandSimulation{
public:
	SandSimulation(const Settings& settings) :
		width_(settings.particleNumberWidth()),
		height_(settings.particleNumberHeight()),
		grid_(width_ * height_, Particle(ParticleType::Empty)),
		settings_(settings),
		newGrid_(width_ * height_, Particle(ParticleType::Empty)),
		engine_(std::random_device{}()),
		dist_(0, 1){
	};

	Particle& getParticle(int x, int y){ return grid_[x + y * width_];};
	void setParticle(int x, int y, Particle particle){ grid_[x + y * width_] = particle;};
	const std::vector<Particle>& getGrid() const { return grid_;};

	bool isInside(const int x, const int y) const;
	bool canMoveTo(int index);
	bool canMoveToWater(int index);
	bool canMoveToSand(int index);
	bool canMoveToGas(int row, int col);
	void clear();

	void update();

	void updateSand(int row, int col);
	void updateWood(int row, int col);
	void updateWater(int row, int col);
	void updateGas(int row, int col);
	void updateFire(int row, int col);

private:
	const unsigned int width_;
	const unsigned int height_;
	const Settings settings_;
	std::vector<Particle> grid_;
	std::vector<Particle> newGrid_;

	std::default_random_engine engine_;
	std::uniform_int_distribution<> dist_;

};
