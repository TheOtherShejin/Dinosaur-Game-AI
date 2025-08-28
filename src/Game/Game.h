#pragma once

#include "../Context.h"
#include "../Engine/Random.h"
#include "Dinosaur.h"
#include "Cactus.h"
#include "Bird.h"
#include "../Engine/Renderer.h"

class Game {
private:
	int spawnTimer = 0;
	double spawnTime = INITIAL_SPAWN_TIME;

	void CreateObstacle(std::vector<Cactus>* objects);

	void UpdatePosition(double dt);
	void HandleCollision();
	void SpawnObstacle();


	void UpdateSprite();
public:
	Dinosaur dino;
	Bird bird;
	double speed = 425.0;
	double score = 0, highScore = 0;
	sf::Text text;
	sf::Font font;
	std::vector<Cactus> cactus;
	std::vector<StaticSprite> grounds;
	std::vector<StaticSprite> clouds;

	Game();
	void Restart();
	void Input(sf::Event& event);
	void Update(double dt);
	void Draw();
};