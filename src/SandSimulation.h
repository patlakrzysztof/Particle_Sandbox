#include <vector>
#include "Particle.h"

class SandSimulation {
public:
	Particle& getParticle(int x, int y);
	SandSimulation(int width, int height) :width_(width), height_(height), grid_(width* height, Particle(ParticleType::Empty)) {};
	void setParticle(int x, int y, Particle particle);
	void update();
private:
	int width_;
	int height_;
	std::vector<Particle> grid_;
};