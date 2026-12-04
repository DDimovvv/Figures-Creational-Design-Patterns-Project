#pragma once
#include "figure_factory.h"
#include <string>
#include <memory>

class AbstractFigureFactory {
public:
	std::unique_ptr<FigureFactory> createFactory(const std::string& factoryType, const std::string& filePath = "") const;
};