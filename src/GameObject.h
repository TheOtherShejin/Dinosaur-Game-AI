#pragma once

#include "Context.h"
#include "AABB.h"
#include "Sprite.h"

class GameObject {
public:
	double x, y;
	AABB aabb;

	virtual void Update(double dt) = 0;
	virtual void Draw(sf::RenderWindow& window) = 0;
};