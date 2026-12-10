#include "random_figure_factory.h"
#include "triangle.h"
#include "circle.h"
#include "rectangle.h"
#include "figure_register.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <vector>
#include <string>

RandomFigureFactory::RandomFigureFactory() : gen(std::random_device{}()) {};

std::unique_ptr<Figure> RandomFigureFactory::create(){
	std::vector<std::string> names = FigureRegister::instance().names();

	std::uniform_int_distribution<std::size_t> figuresRange(0, names.size() - 1);
	std::uniform_real_distribution<double> paramRange(1.0, 100.0);
	std::size_t num = figuresRange(gen);
	const auto& entry = FigureRegister::instance().get(names[figuresRange(gen)]);
	for (size_t i = 0; i < 1000; ++i) {
		std::vector<double> params;
		for (size_t j = 0; j < entry.paramCount; ++j) {
			params.push_back(paramRange(gen));
		}
		try {
			return entry.create(params);
		}
		catch (const std::invalid_argument&) {}
	}
	throw std::logic_error("cannot generate a valid figure");
}