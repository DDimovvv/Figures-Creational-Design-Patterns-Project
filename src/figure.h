#pragma once

#include "string_convertible.h"

class Figure : public StringConvertible {
public:
	virtual double perimeter() const = 0;
	virtual ~Figure() = default;
};