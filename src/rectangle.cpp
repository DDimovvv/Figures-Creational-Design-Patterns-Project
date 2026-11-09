#include "rectangle.h"
#include "validation.h"

Rectangle::Rectangle(double aData, double bData) : a(aData), b(bData) {
    validation::requirePositive(a, "side a");
    validation::requirePositive(b, "side b");

    validation::requireFinitePerimeter(2*(a + b));
}

double Rectangle::perimeter() const {
	return 2 * (a + b);
}