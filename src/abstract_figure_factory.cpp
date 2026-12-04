#include "abstract_figure_factory.h"
#include "random_figure_factory.h"
#include "stream_figure_factory.h"
#include <iostream>
#include <stdexcept>
#include <fstream>

std::unique_ptr<FigureFactory> AbstractFigureFactory::createFactory(const std::string& factoryType, const std::string& filePath) const {
	if (factoryType == "random") {
		return std::make_unique<RandomFigureFactory>();
	}
	if (factoryType == "stdin") {
		return std::make_unique<StreamFigureFactory>(std::cin);
	}
	if (factoryType == "file") {
		std::unique_ptr<std::ifstream> ifs = std::make_unique<std::ifstream>(filePath);
		if (!(*ifs)) {
			throw std::invalid_argument("invalid file path");
		}
		return std::make_unique<StreamFigureFactory>(std::move(ifs));
	}
	throw std::invalid_argument("invalid input type");
}