#include <iostream>
#include "Game/Game.h"

/*

	// 12-08-2025 9:30 PM
	To those who dared to go through this code, leave.
	The chaos that is this source code is not bareable to mankind.
	Thousands of crimes were commited against the standard coding practices to make this in a weekend.
	And to those who did not heed my warning, godspeed.

*/

int main() {
	sf::ContextSettings settings;
	settings.antialiasingLevel = 8;
	sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), TITLE, 7U, settings);
	window.setFramerateLimit(FPS);
	window.setVerticalSyncEnabled(true);

	sf::View view(sf::FloatRect(0, 0, V_WIDTH, V_HEIGHT));
	window.setView(view);

	Renderer::window = &window;

	Game game;
	double dt = 1.0 / FPS;
	while (window.isOpen()) {
		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
				window.close();
				break;
			}
		}
		game.Input(event);
	
		game.Update(dt);

		Renderer::Clear();
		game.Draw();
		Renderer::Display();
	}

	return 0;
}