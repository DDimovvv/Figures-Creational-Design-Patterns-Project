#pragma once

#include "string_to_figure.h"
#include "figure_factory.h"
#include <iostream>

class StreamFigureFactory : FigureFactory {
public:
	StreamFigureFactory(std::istream& isData);
	virtual Figure* create() override;
private:
	std::istream& is;
	StringToFigure converter;
};