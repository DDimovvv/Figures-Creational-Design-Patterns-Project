#include "rectangle.h"
#include "validation.h"
#include "figure_register.h"
#include <string>
#include <sstream>

Rectangle::Rectangle(double aData, double bData) : a(aData), b(bData) {
    validation::requirePositive(a, "side a");
    validation::requirePositive(b, "side b");

    validation::requireFinitePerimeter(2*(a + b));
}

double Rectangle::perimeter() const {
	return 2 * (a + b);
}

std::string Rectangle::toString() const {
    std::ostringstream oss;
    oss << "rectangle" << ' ' << a << ' ' << b;
    return oss.str();
}

Figure* Rectangle::clone() const {
    return new Rectangle(*this);
}

namespace {
    [[maybe_unused]] const bool registered = FigureRegister::instance().add(
        "rectangle",
        2,
        [](const std::vector<double>& params) {
            return std::make_unique<Rectangle>(params[0], params[1]);
        });
}