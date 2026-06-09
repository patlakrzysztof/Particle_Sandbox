#include "App.h"

#include "UI/GridShape.h"

void App::runFrame()
{
	if (!window_.isOpen())
		return;

	window_.setActive(true);

	window_.resetGLStates();

	while (const std::optional event = window_.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
			window_.close();

		if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
			if (keyPressed->code == sf::Keyboard::Key::Space) {
				settings_.nextBrush();
				std::cout << settings_.iBrush << '\n';
			}
			if (keyPressed->code == sf::Keyboard::Key::R) {
				sandSimulation_.clear();
			}
		}

		// if(const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
		// 	mousePosition_.x = mouseMoved->position.x;
		// 	mousePosition_.y = mouseMoved->position.y;
		// }

		mousePosition_ = sf::Mouse::getPosition(window_);

		if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
		{
			if (mousePressed->button == sf::Mouse::Button::Left)
			{
				leftMousePressed_ = true;
			}
			else if (mousePressed->button == sf::Mouse::Button::Right)
			{
				rightMousePressed_ = true;
			}
		}

		if(const auto* mouseMoved = event->getIf<sf::Event::MouseButtonReleased>()) {
			leftMousePressed_ = false;
			rightMousePressed_ = false;
		}
	}

	const int x = mousePosition_.x/settings_.particleSize;
	const int y = mousePosition_.y/settings_.particleSize;

	const int radius = settings_.hoverRadius;

	static std::vector<sf::Vector2i> prev;

	for (sf::Vector2i vec : prev) {
		if (sandSimulation_.getParticle(vec.x, vec.y).getType() == ParticleType::Hovered) {
			sandSimulation_.setParticle(vec.x, vec.y, ParticleType::Empty);
		}
	}

	prev.clear();

	// brush
	for (int dy = -radius; dy <= radius; ++dy) {
		for (int dx = -radius; dx <= radius; ++dx) {

			if (dx * dx + dy * dy > radius * radius)
				continue;

			const int new_x = x + dx;
			const int new_y = y + dy;


			if (!sandSimulation_.isInside(new_x, new_y))
				continue;

			prev.emplace_back(new_x, new_y);

			if (!leftMousePressed_ &&
				sandSimulation_.getParticle(new_x, new_y).getType() == ParticleType::Empty)
			{
				sandSimulation_.setParticle(new_x, new_y, ParticleType::Hovered);
			}

			if (leftMousePressed_ &&
				sandSimulation_.getParticle(new_x, new_y).getType() == ParticleType::Empty)
			{
				sandSimulation_.setParticle(new_x, new_y, settings_.currentBrush);
			}

			if (rightMousePressed_ &&
				sandSimulation_.getParticle(new_x, new_y).getType() != ParticleType::Empty) {
				sandSimulation_.setParticle(new_x, new_y, ParticleType::Empty);
			}
		}
	}

	window_.clear();
	update();
	render();
	window_.display();

	window_.setActive(false);
}

void App::update() {
	if (run_) {
		sandSimulation_.update();
	}
	simulationImage_.update(sandSimulation_.getGrid());
}

void App::render() {
	window_.draw(simulationImage_);

	if (showGrid_ && settings_.particleSize >= 3)
		window_.draw(gridShape_);
}

void App::initWindow() {
	if (!window_.isOpen()) {
		window_.create(sf::VideoMode({settings_.windowWidth, settings_.windowHeight}), "Particle sandbox");
		window_.setFramerateLimit(60);
	}
}


