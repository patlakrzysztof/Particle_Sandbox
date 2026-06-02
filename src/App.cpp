#include "App.h"

#include "GridShape.h"

App::App() {

}

void App::run()
{
	sf::RenderWindow window_(sf::VideoMode({ 200, 200 }), "SFML works!");

	sf::CircleShape shape(100.f);
	shape.setFillColor(sf::Color::Green);

	while (window_.isOpen())
	{
		while (const std::optional event = window_.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window_.close();
		}

		window_.clear();

		update();
		render(window_);

		window_.display();
	}
}

void App::update()
{}

void App::render(const sf::RenderWindow& renderWindow) {
	// window_.draw()
}
