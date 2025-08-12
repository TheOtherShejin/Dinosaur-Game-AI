#pragma once

#include "Context.h"
#include "Dinosaur.h"
#include "Cactus.h"
#include "Random.h"
#include "Bird.h"

class Game {
private:
	void CreateObstacle(std::vector<Cactus>* objects);

	int spawnTimer = 0;
	double spawnTime = INITIAL_SPAWN_TIME;
public:
	Dinosaur dino;
	Bird bird;
	double speed = 425.0;
	double score = 0, highScore = 0;
	sf::Text text;
	sf::Font font;
	std::vector<Cactus> objects;
	std::vector<StaticSprite> grounds;
	std::vector<StaticSprite> clouds;

	Game();
	void Restart();
	void Input(sf::Event& event);
	void Update(double dt);
	void Draw(sf::RenderWindow& window);
};