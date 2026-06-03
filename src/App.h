#include <SFML/Graphics.hpp>

#include "GridShape.h"
#include "SandSimulation.h"
#include "Settings.h"
#include "SimulationImage.h"
#include <iostream>
#include <math.h>

#include "Converter.h"

class App {
public:
	App() : settings_(),
		window_(sf::VideoMode({settings_.windowWidth, settings_.windowHeight}), "Particle sandbox"),
		gridShape_(settings_.windowWidth, settings_.windowHeight, settings_.particleSize),
		sandSimulation_(settings_),
		simulationImage_(settings_),
		mousePressed_(false),
	mousePosition_({0, 0})
	{ Converter::setSettings(settings_); window_.setFramerateLimit(20); };

	void run();
	void update();
	void render();
	void init();

private:
	Settings settings_;
	sf::RenderWindow window_;
	GridShape gridShape_;
	SandSimulation sandSimulation_;
	SimulationImage simulationImage_;
	sf::Vector2i mousePosition_;
	bool mousePressed_;
};
