#pragma once

#include "figure_factory.h"
#include <random>

class RandomFigureFactory : FigureFactory {
public:
	RandomFigureFactory();
	virtual Figure* create() override;
private:
	std::mt19937 gen;
};