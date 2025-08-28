#pragma once

#include "Sprite.h"
#include <vector>

class SpriteList {
private:
	SpriteList() {}

public:
	std::vector<Sprite> sprites;

	void CreateSprite(Sprite sprite) {
		sprites.push_back(sprite);
	}
};