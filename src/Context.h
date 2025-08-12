#pragma once

#include <iostream>
#include <string>

const int WIDTH = 1366, HEIGHT = 706; // Window Size
const int V_WIDTH = 600, V_HEIGHT = 310; // Viewport Size
const double FPS = 60;
const std::string TITLE = "Dinosaur Game AI";

const double DINO_X = 10, DINO_Y = V_HEIGHT/2 + 4;
const double DINO_WIDTH = 44, DINO_HEIGHT = 47;
const double DINO_DUCK_WIDTH = 59, DINO_DUCK_HEIGHT = 30;
const double DINO_JUMP_HEIGHT = 2 * DINO_HEIGHT; // Maximum jump height
const double DINO_JUMP_TIME = 0.3; // Time to maximum height

const double GROUND_Y = V_HEIGHT/2 + 40;
const double ACCELERATION_X = 3;
const double CLOUD_SPEED = 50;

const int INITIAL_SPAWN_TIME = 120;
const int FINAL_SPAWN_TIME = 45;