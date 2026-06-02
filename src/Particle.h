#pragma once

enum class ParticleType {
	Sand
};

class Particle {

public:
	Particle(ParticleType type) :type_(type) {};

private:
	ParticleType type_;
};