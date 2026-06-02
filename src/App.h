#include <SFML/Graphics.hpp>

#include "Settings.h"

class App {
	const Settings settings_;

	public:
	App();
	void run();
	void update();
	void render(const sf::RenderWindow& renderWindow);
};
