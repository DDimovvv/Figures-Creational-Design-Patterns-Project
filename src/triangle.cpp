#include "triangle.h"
#include "validation.h"
#include <stdexcept>

Triangle::Triangle(double aData, double bData, double cData) : a(aData), b(bData), c(cData) {
    validation::requirePositive(a, "side a");
    validation::requirePositive(b, "side b");
    validation::requirePositive(c, "side c");

    if (a + b < c || a + c < b || b + c < a) {
        throw std::invalid_argument("sides do not form a triangle");
    }

    validation::requireFinitePerimeter(a + b + c);
}

double Triangle::perimeter() const {
	return a + b + c;
}