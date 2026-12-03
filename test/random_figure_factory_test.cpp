#include "catch2/catch_all.hpp"
#include "random_figure_factory.h"
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <numbers>
#include <set>
#include <memory>

constexpr std::size_t SAMPLE_SIZE = 30000;
constexpr double MIN_PARAM_VALUE = 1.0;
constexpr double MAX_PARAM_VALUE = 100.0;

struct ParsedFigure {
	std::string name;
	std::vector<double> params;
};

ParsedFigure parse(const std::string& representation) {
	std::istringstream iss(representation);
	ParsedFigure result;
	iss >> result.name;
	double value;
	while (iss >> value) {
		result.params.push_back(value);
	}
	return result;
}

TEST_CASE("RandomFigureFactory: creates only the known figure types", "[random_factory]") {
	RandomFigureFactory factory;
	for (std::size_t i = 0; i < SAMPLE_SIZE; ++i) {
		std::unique_ptr<Figure> figure(factory.create());
		std::string name = parse(figure->toString()).name;
		REQUIRE((name == "triangle" || name == "circle" || name == "rectangle"));
	}
}

TEST_CASE("RandomFigureFactory: figures have the right number of parameters", "[random_factory]") {
	RandomFigureFactory factory;
	std::map<std::string, std::size_t> figureParamsCount = {
		{"triangle", 3}, {"circle", 1}, {"rectangle", 2}
	};
	for (std::size_t i = 0; i < SAMPLE_SIZE; ++i) {
		std::unique_ptr<Figure> figure(factory.create());
		ParsedFigure parsed = parse(figure->toString());
		REQUIRE(figureParamsCount[parsed.name] == parsed.params.size());
	}
}

TEST_CASE("RandomFigureFactory: parameters are within the expected range", "[random_factory]") {
	RandomFigureFactory factory;
	for (std::size_t i = 0; i < SAMPLE_SIZE; ++i) {
		std::unique_ptr<Figure> figure(factory.create());
		ParsedFigure parsed = parse(figure->toString());
		for (double param : parsed.params) {
			REQUIRE(param <= MAX_PARAM_VALUE);
			REQUIRE(param >= MIN_PARAM_VALUE);
		}
	}
}

TEST_CASE("RandomFigureFactory: perimeters are within the expected range", "[random_factory]") {
	RandomFigureFactory factory;

	for (int i = 0; i < SAMPLE_SIZE; ++i) {
		std::unique_ptr<Figure> figure(factory.create());
		std::string name = parse(figure->toString()).name;
		double perimeter = figure->perimeter();

		if (name == "triangle") {
			REQUIRE(perimeter <= 3 * MAX_PARAM_VALUE);
		}
		else if (name == "rectangle") {
			REQUIRE(perimeter <= 4 * MAX_PARAM_VALUE);
		}
		else {
			REQUIRE(perimeter <= 2 * std::numbers::pi * MAX_PARAM_VALUE);
		}
	}
}

TEST_CASE("RandomFigureFactory: all figure types are created roughly equally often",
	"[random_factory]") {
	RandomFigureFactory factory;
	std::map<std::string, int> counts;

	for (int i = 0; i < SAMPLE_SIZE; ++i) {
		std::unique_ptr<Figure> figure(factory.create());
		++counts[parse(figure->toString()).name];
	}

	REQUIRE(counts["triangle"] > 9000);
	REQUIRE(counts["triangle"] < 11000);
	REQUIRE(counts["circle"] > 9000);
	REQUIRE(counts["circle"] < 11000);
	REQUIRE(counts["rectangle"] > 9000);
	REQUIRE(counts["rectangle"] < 11000);
}

TEST_CASE("RandomFigureFactory: successive figures are not all the same", "[random_factory]") {
	RandomFigureFactory factory;
	std::set<std::string> distinct;

	for (int i = 0; i < 100; ++i) {
		std::unique_ptr<Figure> figure(factory.create());
		distinct.insert(figure->toString());
	}

	REQUIRE(distinct.size() > 1);
}

