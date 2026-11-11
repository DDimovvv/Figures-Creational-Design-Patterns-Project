#include "circle.h"
#include "validation.h"
#include <numbers>
#include <sstream>

Circle::Circle(double rData) : r(rData) {
    validation::requirePositive(r, "radius");

    validation::requireFinitePerimeter(2 * std::numbers::pi * r);
}

double Circle::perimeter() const {
	return std::numbers::pi * 2 * r;
}

std::string Circle::toString() const {
    std::ostringstream oss;
    oss << "circle" << ' ' << r;
    return oss.str();
}

Figure* Circle::clone() const {
    return new Circle(*this);
}