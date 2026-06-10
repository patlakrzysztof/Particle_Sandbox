#pragma once

#include <SFML/Graphics.hpp>

#include "imgui.h"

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
			return {173, 216, 230};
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

inline ImVec4 getImGuiParticleColor(ParticleType particle) {
	sf::Color color = getParticleColor(particle);
	return ImVec4(static_cast<float>(color.r)/255, static_cast<float>(color.g)/255, static_cast<float>(color.b)/255, 1.f);
}

inline const char* getParticleName(ParticleType particle) {
	switch (particle) {
		case ParticleType::Sand:
			return "Piasek";
		case ParticleType::Wood:
			return "Drewno";
		case ParticleType::Water:
			return "Woda";
		case ParticleType::Hovered:
			return "Najechane";
		case ParticleType::Gas:
			return "Gas";
		case ParticleType::Fire:
			return "Ogien";
		default:
			return "Puste";
	}
}

struct ParticleOption {
	const char* name;
	ParticleType type;
	ImVec4 color;
};

class Particle {

public:
	Particle(ParticleType type) :type_(type) {};
	ParticleType getType() const { return type_; };
	void setType(ParticleType type) { type_ = type; };
private:
	ParticleType type_;
	bool solid;
	bool flammable;
	int density;
};

