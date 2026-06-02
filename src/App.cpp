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
