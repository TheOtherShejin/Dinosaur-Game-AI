#pragma once

#include <random>

namespace Random {
	static std::mt19937 rng;

	void Init();
	int	UniformInt(int lowerLimit, int upperLimit);
	double UniformDouble(double lowerLimit, double upperLimit);
	double Gaussian(double mean, double stdDeviation);
}