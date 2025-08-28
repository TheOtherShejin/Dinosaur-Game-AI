#pragma once

#include <SFML/Graphics.hpp>
#include "Sprite.h"

class Renderer {
private:
	Renderer() {}
public:
	static sf::RenderWindow* window;

	static void Clear();
	static void Display();
	static void DrawSprite(Sprite* sprite);
};