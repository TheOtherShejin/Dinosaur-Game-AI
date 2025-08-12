#pragma once

#include "GameObject.h"

/*
	S1 - 228, 2, 17, 35,
	S2 - 245, 2, 34, 35, 
	S3 - 279, 2, 51, 35, 287
	L1 - 332, 2, 25, 50, 
	L2 - 357, 2, 50, 50, 
	L4 - 407, 2, 75, 50, 
*/

class Cactus : public GameObject {
public:
	enum Type {
		SMALL_1, SMALL_2, SMALL_3,
		LARGE_1, LARGE_2, LARGE_4
	};

	Type type;
	StaticSprite sprite;
	static double speed;

	Cactus();
	Cactus(Type type);
	void Update(double dt) override;
	void Draw(sf::RenderWindow& window) override;
};