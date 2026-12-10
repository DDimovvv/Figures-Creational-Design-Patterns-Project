#include "triangle.h"
#include "validation.h"
#include "figure_register.h"
#include <stdexcept>
#include <sstream>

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

std::string Triangle::toString() const {
    std::ostringstream oss;
    oss << "triangle" << ' ' << a << ' ' << b << ' ' << c;
    return oss.str();
}

Figure* Triangle::clone() const {
    return new Triangle(*this);
}

namespace {
    [[maybe_unused]] const bool registered = FigureRegister::instance().add(
        "triangle",
        3,
        [](const std::vector<double>& params) {
            return std::make_unique<Triangle>(params[0], params[1], params[2]);
        });
}