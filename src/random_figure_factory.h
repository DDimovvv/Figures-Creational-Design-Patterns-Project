#pragma once

#include "figure_factory.h"
#include <random>

class RandomFigureFactory : public FigureFactory {
public:
	RandomFigureFactory();
	virtual Figure* create() override;
private:
	std::mt19937 gen;
};