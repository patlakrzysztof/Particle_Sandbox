#pragma once

#include <SFML/Graphics.hpp>

enum class ParticleType {
	Empty,
	Sand,
	Wood,
	Hovered,
	Water,
	Gas,
	Fire
};

inline sf::Color getParticleColor(ParticleType particle) {
	switch (particle) {
		case ParticleType::Sand:
			return {228, 195, 133};
		case ParticleType::Wood:
			return {139, 69, 19};
		case ParticleType::Water:
			return {0, 0, 128};
		case ParticleType::Hovered:
			return {30, 30, 30};
		case ParticleType::Gas:
			return {80, 80, 80};
		case ParticleType::Fire:
			return {255, 0, 0};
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
	bool solid;
	bool flammable;
	int density;
};

