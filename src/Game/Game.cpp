#include "Game.h"

Game::Game() {
	Sprite::Init();
	Random::Init();
	Restart();

	// Load Font
	if (!font.loadFromFile("assets/PressStart2P-Regular.ttf"))
		std::cout << "Failed to load font.\n";
	text.setFont(font);
	text.setCharacterSize(8);
	text.setScale(1.5, 1.5);
	text.setLineSpacing(1.5);
	const_cast<sf::Texture&>(font.getTexture(text.getCharacterSize())).setSmooth(false);
	text.setFillColor(sf::Color::Black);

	grounds.push_back(StaticSprite(BoundingBox(2, 54, 1200, 12)));
	grounds.push_back(StaticSprite(BoundingBox(2, 54, 1200, 12)));
	grounds[0].SetPosition(0, GROUND_Y);
	grounds[1].SetPosition(1200, GROUND_Y);

	for (int i = 0; i < 5; i++)
		clouds.push_back(StaticSprite(BoundingBox(86, 2, 46, 13)));
	for (auto& cloud : clouds) {
		double x = Random::UniformDouble(V_WIDTH, 3*V_WIDTH);
		double y = Random::UniformDouble(10, GROUND_Y - 20);
		cloud.SetPosition(x, y);
	}
}

void Game::Restart() { 
	speed = 425;
	Cactus::speed = speed;
	Bird::speed = 1.2*speed;
	dino.Restart();
	spawnTimer = 0;
	spawnTime = INITIAL_SPAWN_TIME;
	score = 0;
	bird.x = -bird.sprite.GetGlobalBounds().width;
	bird.y = GROUND_Y - 100;
	cactus.clear();
	CreateObstacle(&cactus);
}

void Game::Input(sf::Event& event) {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) dino.Input(JUMP);
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) dino.Input(DUCK);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) Restart();
}

void Game::CreateObstacle(std::vector<Cactus>* objects) {
	objects->push_back(Cactus(Cactus::Type(Random::UniformInt(0, 5))));
}

void Game::Update(double dt) {
	if (!dino.isAlive) {
		highScore = fmax(highScore, score);
		return;
	}

	UpdatePosition(dt);
	HandleCollision();

	// Delete objects that leave the viewport
	if (cactus.size() > 0) {
		if (cactus[0].x < -cactus[0].aabb.width) {
			cactus.erase(cactus.begin());
		}
	}

	SpawnObstacle();

	// Gain Score
	score += 10 * dt;

	speed += ACCELERATION_X * dt;
	Cactus::speed = speed;
	Bird::speed = 1.1*speed;
	if (spawnTime > FINAL_SPAWN_TIME) spawnTime += Random::UniformDouble(-6.0, 2.0) * dt;
	else spawnTime = FINAL_SPAWN_TIME + Random::UniformDouble(-10.0, 10.0);
}

void Game::UpdatePosition(double dt) {
	// Update each objects
	for (auto& cacti : cactus)
		cacti.Update(dt);
	bird.Update(dt);
	dino.Update(dt);

	// Move Ground
	for (auto& ground : grounds) {
		double x = ground.GetPosition().x - speed * dt;
		double y = ground.GetPosition().y;
		ground.SetPosition(x, y);
		if (x <= -1200) ground.SetPosition(1200, y);
	}

	// Move Cloud
	for (auto& cloud : clouds) {
		double x = cloud.GetPosition().x - CLOUD_SPEED * dt;
		double y = cloud.GetPosition().y;
		cloud.SetPosition(x, y);
		if (x <= -46) {
			double newX = Random::UniformDouble(V_WIDTH, 3 * V_WIDTH);
			double newY = Random::UniformDouble(10, GROUND_Y - 20);
			cloud.SetPosition(newX, newY);
		}
	}
}
void Game::HandleCollision() {
	// Check if obstacles collide with dino
	for (auto& cacti : cactus) {
		if (dino.aabb.Intersects(cacti.aabb)) {
			dino.isAlive = false;
			break;
		}
	}
	if (dino.aabb.Intersects(bird.aabb)) dino.isAlive = false;
}
void Game::SpawnObstacle() {
	// Spawn Timer
	spawnTimer++;
	if (spawnTimer >= spawnTime) {
		if (Random::UniformInt(1, 10) == 1 && bird.x < -100) {
			bird.x = V_WIDTH;
			bird.y = DINO_Y + DINO_HEIGHT;
			int gamble = Random::UniformInt(0, 2);
			if (gamble == 0) bird.y -= 90;
			else if (gamble == 1) bird.y -= 40;
			else if (gamble == 2) bird.y -= 65;
		}
		else CreateObstacle(&cactus);
		spawnTimer = 0;
	}
}

void Game::UpdateSprite() {
	bird.UpdateSprite();
	dino.UpdateSprite();
	for (auto& cacti : cactus) cacti.UpdateSprite();
}

void Game::Draw() {
	UpdateSprite();

	// World
	for (auto& cloud : clouds) Renderer::DrawSprite(&cloud);
	for (auto& ground : grounds) Renderer::DrawSprite(&ground);
	for (auto& cacti : cactus) Renderer::DrawSprite(&cacti.sprite);
	Renderer::DrawSprite(&bird.sprite);
	Renderer::DrawSprite(&dino.sprite);

	// UI
	double padding = 10;
	text.setScale(1.5, 1.5);
	text.setString("HI " + std::to_string((int)highScore) + ' ' + std::to_string((int)score));
	text.setPosition(V_WIDTH - text.getGlobalBounds().width - padding, padding);
	Renderer::window->draw(text);

	std::string ui = "Jump [Up Arrow | Space]\nDuck [Down Arrow]\nRestart [Enter]\nQuit [Escape]";
	text.setScale(1, 1);
	text.setString(ui);
	text.setPosition(10, 10);
	Renderer::window->draw(text);
}