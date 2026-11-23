#pragma once
#include "figure_factory.h"
#include <string>

class AbstractFigureFactory {
public:
	FigureFactory* createFactory(const std::string& factoryType, const std::string& filePath = "") const;
};