#include "string_to_figure.h"
#include <sstream>
#include <stdexcept>
#include "triangle.h"
#include "circle.h"
#include "rectangle.h"
#include "figure_register.h"

namespace {
	double readDouble(std::istringstream& iss) {
		std::string token;
		if (!(iss >> token)) {
			throw std::invalid_argument("missing parameter");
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

	const auto& entry = FigureRegister::instance().get(name);

	std::vector<double> params;
	for (size_t i = 0; i < entry.paramCount; ++i) {
		params.push_back(readDouble(iss));
	}
	excpectNoParameters(iss);
	return entry.create(params);
}