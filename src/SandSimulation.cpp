#include "SandSimulation.h"

Particle& SandSimulation::getParticle(int x, int y) {
	return grid_[x + y * width_];
}

void SandSimulation::setParticle(int x, int y, Particle particle) {
	grid_[x + y * width_] = particle;
}

void SandSimulation::update() {
	
};