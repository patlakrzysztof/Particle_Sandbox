#include <SFML/Graphics.hpp>

#include "UI/GridShape.h"
#include "simulation/SandSimulation.h"
#include "settings/Settings.h"
#include "UI/SimulationImage.h"
#include <iostream>
#include <imgui.h>

#include "utils/Utils.h"

class App {
public:
	App(const Settings &settings) : settings_(settings),
		gridShape_(settings_.windowWidth, settings_.windowHeight, settings_.particleSize),
		sandSimulation_(settings_),
		simulationImage_(settings_),
		leftMousePressed_(false),
		rightMousePressed_(false),
		mousePosition_({0, 0}),
		run_(true),
		showGrid_(true)

	{ Utils::setSettings(settings_); };

	void runFrame();
	void update();
	void render();
	void initWindow();

	bool isWindowOpen() const { return window_.isOpen(); }
	void setBrushRadius(const int radius) { settings_.hoverRadius = radius; }

	void stop() {run_ = false;}
	void start() {run_ = true;}
	bool& getRunState() {return run_;}
	bool& getGridState() {return showGrid_;}
	bool& getDrippingSandState() {return settings_.drippingSand;}

	void setFps(int fps) {window_.setFramerateLimit(fps);}
	void setBrush(ParticleType particleType) {settings_.currentBrush = particleType;}

private:
	Settings settings_;
	sf::RenderWindow window_;
	GridShape gridShape_;
	SandSimulation sandSimulation_;
	SimulationImage simulationImage_;
	sf::Vector2i mousePosition_;
	bool leftMousePressed_;
	bool rightMousePressed_;
	bool run_;
	bool showGrid_;
};
