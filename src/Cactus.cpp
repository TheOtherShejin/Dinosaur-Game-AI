#include "Cactus.h"

double Cactus::speed;

Cactus::Cactus() {}
Cactus::Cactus(Type type) {
	BoundingBox bbox, aabbBox;

	x = V_WIDTH;
	y = GROUND_Y - ((type < LARGE_1) ? 24 : 39);

	switch (type)
	{
	case Cactus::SMALL_1:
		bbox = BoundingBox(228, 2, 17, 35);
		aabbBox = BoundingBox(x+3, y+4, 13, 31);
		break;
	case Cactus::SMALL_2:
		bbox = BoundingBox(245, 2, 34, 35);
		aabbBox = BoundingBox(x+3, y+4, 30, 31);
		break;
	case Cactus::SMALL_3:
		bbox = BoundingBox(279, 2, 51, 35);
		aabbBox = BoundingBox(x+3, y+4, 47, 31);
		break;
	case Cactus::LARGE_1:
		bbox = BoundingBox(332, 2, 25, 50);
		aabbBox = BoundingBox(x+3, y+8, 19, 40);
		break;
	case Cactus::LARGE_2:
		bbox = BoundingBox(357, 2, 50, 50);
		aabbBox = BoundingBox(x+3, y+8, 44, 40);
		break;
	case Cactus::LARGE_4:
		bbox = BoundingBox(407, 2, 75, 50);
		aabbBox = BoundingBox(x+3, y+8, 69, 41);
		break;
	}

	sprite = StaticSprite(bbox);
	aabb = AABB(aabbBox.left, aabbBox.top, aabbBox.width, aabbBox.height);
}

void Cactus::Update(double dt) {
	x -= speed * dt;
	aabb.x = x+3;
}

void Cactus::Draw(sf::RenderWindow& window) {
	sprite.SetPosition(x, y);
	sprite.Draw(window);
}
