#pragma once

#include "string_convertible.h"
#include "cloneable.h"

class Figure : public StringConvertible, public Cloneable{
public:
	virtual double perimeter() const = 0;
	virtual ~Figure() = default;
	virtual Figure* clone() const override = 0;
};