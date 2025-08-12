#pragma once

#include "GameObject.h"

class Bird : public GameObject {
public:
	static double speed;
	AnimatedSprite sprite;

	Bird();
	void Update(double dt) override;
	void Draw(sf::RenderWindow& window) override;
};