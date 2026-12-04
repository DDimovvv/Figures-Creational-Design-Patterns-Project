#include "string_to_figure.h"
#include <sstream>
#include <stdexcept>
#include "triangle.h"
#include "circle.h"
#include "rectangle.h"

namespace {
	double readDouble(std::istringstream& iss, std::string name) {
		std::string token;
		if (!(iss >> token)) {
			throw std::invalid_argument("missing parameter: " + name);
		}

		std::size_t pos = 0;
		double value = 0;
		try {
			value = std::stod(token, &pos);
		}
		catch (const std::exception&) {
			throw std::invalid_argument("bad number format: " + token);
		}

		if (pos != token.size()) {
			throw std::invalid_argument("bad number format: " + token);
		}
		return value;
	}

	void excpectNoParameters(std::istringstream& iss) {
		std::string excess;
		if (iss >> excess) {
			throw std::invalid_argument("too many parameters");
		}
	}
}

std::unique_ptr<Figure> StringToFigure::createFrom(const std::string& str) {
	std::istringstream iss(str);
	std::string name;
	if (!(iss >> name)) {
		throw std::invalid_argument("Empty representation");
	}

	if (name == "triangle") {
		double a = readDouble(iss, "side a");
		double b = readDouble(iss, "side b");
		double c = readDouble(iss, "side c");
		excpectNoParameters(iss);
		return std::make_unique<Triangle>(a, b, c);
	}
	if (name == "circle") {
		double r = readDouble(iss, "radius");
		excpectNoParameters(iss);
		return std::make_unique<Circle>(r);
	}
	if (name == "rectangle") {
		double a = readDouble(iss, "side a");
		double b = readDouble(iss, "side b");
		excpectNoParameters(iss);
		return std::make_unique<Rectangle>(a, b);
	}

	throw std::invalid_argument("unknown figure " + name);
}