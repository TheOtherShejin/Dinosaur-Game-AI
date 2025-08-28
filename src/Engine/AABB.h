#pragma once

class AABB {
public:
	double x, y, width, height;

	AABB();
	AABB(double x, double y, double width, double height);
	bool Intersects(const AABB& other) const;
};