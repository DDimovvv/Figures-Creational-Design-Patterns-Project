#pragma once

#include "figure_factory.h"
#include <random>
#include <memory>

class RandomFigureFactory : public FigureFactory {
public:
	RandomFigureFactory();
	virtual std::unique_ptr<Figure> create() override;
private:
	std::mt19937 gen;
};