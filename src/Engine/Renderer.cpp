#include "Renderer.h"

sf::RenderWindow* Renderer::window;

void Renderer::Clear() {
	window->clear(sf::Color::White);
}
void Renderer::DrawSprite(Sprite* sprite) {
	window->draw(sprite->sprite);
}
void Renderer::Display() {
	window->display();
}