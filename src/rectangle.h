#pragma once

#include "figure.h"

class Rectangle : public Figure {
public:
	Rectangle(double aData, double bData);
	virtual double perimeter() const override;
private:
	double a;
	double b;
};