#include "Bird.h"

double Bird::speed;

Bird::Bird() {
	std::vector<BoundingBox> bboxes = {
		BoundingBox(134, 2, 46, 40),
		BoundingBox(180, 2, 46, 40)
	};
	sprite = AnimatedSprite(bboxes, 10);
	aabb = AABB(x+8, y+10, 34, 20);
}
void Bird::Update(double dt) {
	x -= speed * dt;
	aabb.x = x+8;
	aabb.y = y+10;
}
void Bird::Draw(sf::RenderWindow& window) {
	sprite.Tick();
	sprite.SetPosition(x, y);
	sprite.Draw(window);
}