#include <vector>
#include "Particle.h"

class SandSimulation {
public:

	SandSimulation(int width, int height) :width_(width), height_(height), grid_(width* height, Particle(ParticleType::Empty)) {};

	Particle& getParticle(int x, int y){ return grid_[x + y * width_];};

	void setParticle(int x, int y, Particle particle){ grid_[x + y * width_] = particle;};

	std::vector<Particle> getGrid(){ return grid_;};

	void update();
private:
	int width_;
	int height_;
	std::vector<Particle> grid_;
};