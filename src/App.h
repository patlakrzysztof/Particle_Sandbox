#include <SFML/Graphics.hpp>

#include "GridShape.h"
#include "SandSimulation.h"
#include "Settings.h"

class App {
public:
	App() : settings_(),
		window_(sf::VideoMode({settings_.WIDTH, settings_.HEIGHT}), "Particle sandbox"),
		gridShape_(settings_.WIDTH, settings_.HEIGHT, settings_.PARTICLE_SIZE),
		sandSimulation_(settings_.PARTICLE_NUMBER_WIDTH, settings_.PARTICLE_NUMBER_HEIGHT, settings_)
	{};

	void run();
	void update();
	void render();
	void init();

private:
	const Settings settings_;
	sf::RenderWindow window_;
	GridShape gridShape_;
	SandSimulation sandSimulation_;
};
