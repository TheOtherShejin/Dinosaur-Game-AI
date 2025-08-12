#pragma once

#include <SFML/Graphics.hpp>
#include "Context.h"
#include "GameObject.h"`

enum Action {
	JUMP,
	DUCK
};

class Dinosaur : public GameObject {
private:
	AnimatedSprite sprite;
	double jumpVel, gravity;
	std::vector<BoundingBox> runningBbox, duckBbox, jumpBbox, deadBbox;

	void Jump();
	void Duck();
public:
	double yVel;
	bool onGround = true;
	bool isAlive = true;
	bool isDucking = false;

	Dinosaur();
	void Restart();
	void Update(double dt) override;
	void Input(Action action);
	void Draw(sf::RenderWindow& window) override;
};