#pragma once

#include "figure.h"
#include <string>

class Circle : public Figure {
public:
	Circle(double rData);
	virtual double perimeter() const override;
	virtual std::string toString() const override;
	virtual Figure* clone() const override;
private:
	double r;
};