#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

typedef sf::IntRect BoundingBox;

class Sprite {
public:
	static sf::Texture spritesheet;
	sf::Sprite sprite;

	static void Init();
	void SetPosition(float x, float y);
	sf::Vector2f GetPosition() const;
	sf::FloatRect GetGlobalBounds() const;
};

class StaticSprite : public Sprite {
public:
	StaticSprite();
	StaticSprite(BoundingBox bbox);
};

class AnimatedSprite : public Sprite {
public:
	std::vector<BoundingBox> bboxes;
	int framePeriod;
	int tick = 0;
	int currentBbox = 0;

	AnimatedSprite();
	AnimatedSprite(std::vector<BoundingBox> bboxes, int framePeriod);
	void Tick();
};