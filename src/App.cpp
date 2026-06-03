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

		window_.clear();

		update();
		render();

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
