#include "random_figure_factory.h"
#include "triangle.h"
#include "circle.h"
#include "rectangle.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>

RandomFigureFactory::RandomFigureFactory() : gen(std::random_device{}()) {};

std::unique_ptr<Figure> RandomFigureFactory::create() 
{
	std::uniform_int_distribution<std::size_t> figuresRange(1, 3);
	std::uniform_real_distribution<double> paramRange(1.0, 100.0);
	std::size_t num = figuresRange(gen);
	switch (num) {
	case 1: 
		{
			//will oftern throw ecxept: to fix
			double a = paramRange(gen);
			double b = paramRange(gen);
			double low = std::max(1.0, std::abs(a - b) + 0.01);
			double high = std::min(100.0, a + b - 0.01);
			std::uniform_real_distribution<double> third(low, high);
			double c = third(gen);
			return std::make_unique<Triangle>(a, b, c);
		}
	case 2:
		{
			double r = paramRange(gen);
			return std::make_unique<Circle>(r);
		}
	case 3:
		{
			double a = paramRange(gen);
			double b = paramRange(gen);
			return std::make_unique<Rectangle>(a, b);
		}
	default:
		throw std::logic_error("unexpected figure type");
	}
}