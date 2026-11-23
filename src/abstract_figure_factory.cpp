#include "abstract_figure_factory.h"
#include "figure_factory.h"
#include "random_figure_factory.h"
#include "stream_figure_factory.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <memory>

FigureFactory* AbstractFigureFactory::createFactory(const std::string& factoryType, const std::string& filePath) const {
	if (factoryType == "random") {
		return new RandomFigureFactory();
	}
	if (factoryType == "stdin") {
		return new StreamFigureFactory(std::cin);
	}
	if (factoryType == "file") {
		std::unique_ptr<std::ifstream> ifs = std::make_unique<std::ifstream>(filePath);
		if (!(*ifs)) {
			throw std::invalid_argument("invalid file path");
		}
		return new StreamFigureFactory(std::move(ifs));
	}
	throw std::invalid_argument("invalid input type");
}