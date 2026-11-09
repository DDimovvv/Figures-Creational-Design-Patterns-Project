#pragma once

namespace validation {
	void requirePositive(double arg, const char* argName);
	void requireFinitePerimeter(double perimeter);
}