#include "App.h"

#include "GridShape.h"

// App::App() {
// 	init();
// }

void App::run()
{
	while (window_.isOpen())
	{
		while (const std::optional event = window_.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window_.close();

			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
				if (keyPressed->code == sf::Keyboard::Key::R) {
					(++settings_.iBrush)%=(settings_.brushTypes.size()) ;
					std::cout << settings_.iBrush << '\n';
				}
			}

			if(const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
				mousePosition_.x = mouseMoved->position.x;
				mousePosition_.y = mouseMoved->position.y;
			}

			if(const auto* mouseMoved = event->getIf<sf::Event::MouseButtonPressed>()) {
				mousePressed_ = true;
			}

			if(const auto* mouseMoved = event->getIf<sf::Event::MouseButtonReleased>()) {
				mousePressed_ = false;
			}
		}

		const int x = mousePosition_.x/settings_.PARTICLE_SIZE;
		const int y = mousePosition_.y/settings_.PARTICLE_SIZE;

		const int radius = settings_.HOVER_BLOCK_RADIUS;

		for (int dy = -radius; dy <= radius; ++dy) {
			for (int dx = -radius; dx <= radius; ++dx) {

				if (dx * dx + dy * dy > radius * radius)
					continue;

				const int new_x = x + dx;
				const int new_y = y + dy;

				if (!sandSimulation_.isInside(new_x, new_y))
					continue;

				if (!mousePressed_ &&
					sandSimulation_.getParticle(new_x, new_y).getType() == ParticleType::Empty)
				{
					sandSimulation_.setParticle(new_x, new_y, ParticleType::Hovered);
				}

				if (mousePressed_ &&
					sandSimulation_.getParticle(new_x, new_y).getType() == ParticleType::Empty)
				{
					sandSimulation_.setParticle(new_x, new_y, settings_.brushTypes[settings_.iBrush]);
				}
			}
		}

		window_.clear();

		update();
		render();

		for (int dy = -radius; dy <= radius; ++dy) {
			for (int dx = -radius; dx <= radius; ++dx) {

				if (dx * dx + dy * dy > radius * radius)
					continue;

				const int new_x = x + dx;
				const int new_y = y + dy;

				if (!sandSimulation_.isInside(new_x, new_y))
					continue;

				if (!mousePressed_ &&
					sandSimulation_.getParticle(new_x, new_y).getType() == ParticleType::Hovered)
				{
					sandSimulation_.setParticle(new_x, new_y, ParticleType::Empty);
				}
			}
		}

		window_.display();


	}
}

void App::update() {
	sandSimulation_.update();
}

void App::render() {
	window_.draw(sandSimulation_);
	window_.draw(gridShape_);
}

void App::init() {

}
