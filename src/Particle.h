#pragma once

enum class ParticleType {
	Empty,Sand
};

class Particle {

public:
	Particle(ParticleType type) :type_(type) {};
	ParticleType getType() { return type_; };

private:
	ParticleType type_;
};