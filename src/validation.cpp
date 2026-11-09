#include "validation.h"
#include <cmath>
#include <stdexcept>
#include <string>

void validation::requirePositive(double arg, const char* name){
	if (arg <= 0.0) {
		throw std::invalid_argument(std::string(name) + " must be a positive number");
	}
}

void validation::requireFinitePerimeter(double perimeter) {
	if (!std::isfinite(perimeter)) {
		throw std::overflow_error("perimeter overflows double");
	}
}