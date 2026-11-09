#include "circle.h"
#include "validation.h"
#include<numbers>

Circle::Circle(double rData) : r(rData) {
    validation::requirePositive(r, "radius");

    validation::requireFinitePerimeter(2 * std::numbers::pi * r);
}

double Circle::perimeter() const {
	return std::numbers::pi * 2 * r;
}