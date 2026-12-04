#pragma once

#include <figure.h>
#include <string>
#include <memory>

class StringToFigure {
public:
	virtual std::unique_ptr<Figure> createFrom(const std::string& representation);
	virtual ~StringToFigure() = default;
};