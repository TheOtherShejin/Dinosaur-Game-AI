#include "AABB.h"

AABB::AABB() : x(0), y(0), width(0), height(0) {}

AABB::AABB(double x, double y, double width, double height)
	: x(x), y(y), width(width), height(height) {}

bool AABB::Intersects(const AABB& other) const {
	return !(
		x + width <= other.x ||
		x > other.x + other.width ||
		y + height <= other.y ||
		y > other.y + other.height
	);
}