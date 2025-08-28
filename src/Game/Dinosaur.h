#pragma once

#include <SFML/Graphics.hpp>
#include "../Context.h"
#include "GameObject.h"`

enum Action {
	JUMP,
	DUCK
};

class Dinosaur : public GameObject {
private:
	double jumpVel, gravity;
	std::vector<BoundingBox> runningBbox, duckBbox, jumpBbox, deadBbox;

	void Jump();
	void Duck();
public:
	AnimatedSprite sprite;
	double yVel;
	bool onGround = true;
	bool isAlive = true;
	bool isDucking = false;

	Dinosaur();
	void Restart();
	void Input(Action action);
	void Update(double dt) override;
	void UpdateSprite() override;
};