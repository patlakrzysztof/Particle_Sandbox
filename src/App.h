#include <SFML/Graphics.hpp>

#include "UI/GridShape.h"
#include "simulation/SandSimulation.h"
#include "settings/Settings.h"
#include "UI/SimulationImage.h"
#include <iostream>
#include <math.h>

#include "utils/Utils.h"

class App {
public:
	App() : settings_(),
		window_(sf::VideoMode({settings_.windowWidth, settings_.windowHeight}), "Particle sandbox"),
		gridShape_(settings_.windowWidth, settings_.windowHeight, settings_.particleSize),
		sandSimulation_(settings_),
		simulationImage_(settings_),
		leftMousePressed_(false),
		rightMousePressed_(false),
		mousePosition_({0, 0})
	{ Utils::setSettings(settings_); window_.setFramerateLimit(settings_.fps); };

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
	bool leftMousePressed_;
	bool rightMousePressed_;
};
