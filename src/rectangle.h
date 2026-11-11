#pragma once

#include "figure.h"
#include <string>

class Rectangle : public Figure {
public:
	Rectangle(double aData, double bData);
	virtual double perimeter() const override;
	virtual std::string toString() const override;
	virtual Figure* clone() const override;
private:
	double a;
	double b;
};