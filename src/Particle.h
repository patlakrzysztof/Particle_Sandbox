#pragma once

#include <SFML/Graphics.hpp>

enum class ParticleType {
	Empty,Sand
};

inline sf::Color getParticleColor(ParticleType particle) {
	switch (particle) {
		case ParticleType::Sand:
			return {228, 195, 133};
		default:
			return {0, 0, 0};
	}
}

class Particle {

public:
	Particle(ParticleType type) :type_(type) {};
	ParticleType getType() { return type_; };
	void setType(ParticleType type) { type_ = type; };
private:
	ParticleType type_;
};

