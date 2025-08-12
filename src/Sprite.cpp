#include "Sprite.h"


sf::Texture Sprite::spritesheet;
void Sprite::Init() {
	spritesheet.loadFromFile("assets/spritesheet.png");
}
void Sprite::SetPosition(float x, float y) {
	sprite.setPosition(x, y);
}
sf::Vector2f Sprite::GetPosition() const {
	return sprite.getPosition();
}
sf::FloatRect Sprite::GetGlobalBounds() const {
	return sprite.getGlobalBounds();
}

StaticSprite::StaticSprite() {}
StaticSprite::StaticSprite(BoundingBox bbox) {
	sprite = sf::Sprite(spritesheet, bbox);
}
void StaticSprite::Draw(sf::RenderWindow& window) {
	window.draw(sprite);
}

AnimatedSprite::AnimatedSprite() {}
AnimatedSprite::AnimatedSprite(std::vector<BoundingBox> bboxes, int framePeriod)
	: bboxes(bboxes), framePeriod(framePeriod) {
	sprite = sf::Sprite(spritesheet, bboxes[0]);
}
void AnimatedSprite::Tick() {
	tick++;
	if (tick >= framePeriod) {
		currentBbox = (currentBbox + 1) % bboxes.size();
		sprite.setTextureRect(bboxes[currentBbox]);
		tick = 0;
	}
}
void AnimatedSprite::Draw(sf::RenderWindow& window) {
	window.draw(sprite);
}
