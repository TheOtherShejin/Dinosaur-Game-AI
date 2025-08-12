#include "Dinosaur.h"

void Dinosaur::Jump() {
	if (!onGround) return;
	yVel = -jumpVel;
	onGround = false;
}
void Dinosaur::Duck() {
	isDucking = true;
	aabb = AABB(x+14, y+21, 39, 19);
	// 1126, 23, 39, 19
}	// 1185, 23, 39, 19

Dinosaur::Dinosaur() {
	x = DINO_X;
	y = DINO_Y;

	runningBbox = {
		BoundingBox(936, 2, DINO_WIDTH, DINO_HEIGHT),
		BoundingBox(980, 2, DINO_WIDTH, DINO_HEIGHT)
	};
	jumpBbox = { BoundingBox(848, 2, DINO_WIDTH, DINO_HEIGHT) };
	duckBbox = {
		BoundingBox(1112, 2, DINO_DUCK_WIDTH, DINO_HEIGHT),
		BoundingBox(1171, 2, DINO_DUCK_WIDTH, DINO_HEIGHT)
	};
	deadBbox = { BoundingBox(1070, 4, 40, 43) };
	sprite = AnimatedSprite(runningBbox, 6);

	jumpVel = 2 * DINO_JUMP_HEIGHT / DINO_JUMP_TIME;
	gravity = jumpVel / DINO_JUMP_TIME;
	aabb = AABB(x+6, y+1, 31, 41);
}
void Dinosaur::Restart() {
	isAlive = true;
	y = DINO_Y;
	yVel = 0;
}
void Dinosaur::Update(double dt) {
	if (onGround) return;
	double g = isDucking ? 4 * gravity : gravity;
	y += yVel * dt + 0.5 * g * dt * dt;
	yVel += gravity * dt;

	if (y >= DINO_Y && !onGround) {
		y = DINO_Y;
		onGround = true;
		sprite.currentBbox = 0;
	}
}
void Dinosaur::Input(Action action) {
	if (!isAlive) return;
	isDucking = false;
	switch (action) {
	case JUMP:
		Jump();
		break;
	case DUCK:
		Duck();
		break;
	}
}
void Dinosaur::Draw(sf::RenderWindow& window) {
	if (!isAlive) sprite.bboxes = deadBbox;
	else {
		if (isDucking) sprite.bboxes = duckBbox;
		else {
			if (!onGround) sprite.bboxes = jumpBbox;
			else sprite.bboxes = runningBbox;
		}
	}

	isDucking = false;
	aabb = AABB(x + 6, y + 1, 31, 41);
	sprite.Tick();
	sprite.SetPosition(x, y);
	sprite.Draw(window);
}