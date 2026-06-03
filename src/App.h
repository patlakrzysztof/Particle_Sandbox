#include <SFML/Graphics.hpp>

#include "GridShape.h"
#include "SandSimulation.h"
#include "Settings.h"
#include <iostream>
#include <math.h>

#include "Converter.h"

class App {
public:
	App() : settings_(),
		window_(sf::VideoMode({settings_.WINDOW_WIDTH, settings_.WINDOW_HEIGHT}), "Particle sandbox"),
		gridShape_(settings_.WINDOW_WIDTH, settings_.WINDOW_HEIGHT, settings_.PARTICLE_SIZE),
		sandSimulation_(settings_), mousePressed_(false), mousePosition_({0, 0})
	{ Converter::setSettings(settings_); window_.setFramerateLimit(60); };

	void run();
	void update();
	void render();
	void init();

private:
	Settings settings_;
	sf::RenderWindow window_;
	GridShape gridShape_;
	SandSimulation sandSimulation_;
	sf::Vector2i mousePosition_;
	bool mousePressed_;
};
