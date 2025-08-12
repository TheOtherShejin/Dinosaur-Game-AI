#include "Random.h"

void Random::Init() {
	std::random_device dev;
	rng = std::mt19937(dev());
}

int	Random::UniformInt(int lowerLimit, int upperLimit) {
	std::uniform_int_distribution<int> dist(lowerLimit, upperLimit); // distribution in range [lowerLimit, upperLimit]
	return dist(rng);
}

double Random::UniformDouble(double lowerLimit, double upperLimit) {
	std::uniform_real_distribution<double> dist(lowerLimit, upperLimit); // distribution in range [lowerLimit, upperLimit]
	return dist(rng);
}

double Random::Gaussian(double mean, double stdDeviation) {
	std::normal_distribution<double> dist(mean, stdDeviation);
	return dist(rng);
}