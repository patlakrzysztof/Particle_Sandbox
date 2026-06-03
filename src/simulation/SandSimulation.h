#pragma once

#include <vector>
#include "Particle.h"
#include "../settings/Settings.h"

#include "SFML/Graphics.hpp"

class SandSimulation{
public:

	SandSimulation(const Settings& settings) :
		width_(settings.particleNumberWidth()), height_(settings.particleNumberHeight()),
		grid_(width_ * height_, Particle(ParticleType::Empty)), settings_(settings),
		newGrid_(width_ * height_, Particle(ParticleType::Empty)) {
		// vertexArray_.setPrimitiveType(sf::PrimitiveType::Triangles);
		// vertexArray_.resize(width_ * height_ * 6);
	};

	Particle& getParticle(int x, int y){ return grid_[x + y * width_];};
	void setParticle(int x, int y, Particle particle){ grid_[x + y * width_] = particle;};
	std::vector<Particle> getGrid(){ return grid_;};
	bool isInside(const int x, const int y) const;
	void clear();

	void update();
private:
	const unsigned int width_;
	const unsigned int height_;
	const Settings settings_;
	std::vector<Particle> grid_;
	std::vector<Particle> newGrid_;

};
