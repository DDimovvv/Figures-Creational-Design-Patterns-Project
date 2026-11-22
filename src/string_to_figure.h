#pragma once

#include <figure.h>
#include <string>

class StringToFigure {
public:
	virtual Figure* createFrom(const std::string& representation);
	virtual ~StringToFigure() = default;
};