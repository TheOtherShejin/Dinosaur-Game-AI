#pragma once

#include "../Context.h"
#include "../Engine/AABB.h"
#include "../Engine/Sprite.h"
#include "../Engine/Renderer.h"

class GameObject {
public:
	double x, y;
	AABB aabb;

	virtual void Update(double dt) = 0;
	virtual void UpdateSprite() = 0;
};