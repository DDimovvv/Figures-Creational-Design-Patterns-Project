#pragma once

#include <figure.h>
#include <string>

class StringToFigure {
public:
	virtual Figure* createFrom(std::string representation);
	virtual ~StringToFigure() = default;
};