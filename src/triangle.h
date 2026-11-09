#pragma once

#include "figure.h"

class Triangle : public Figure{
public:
	Triangle(double aData, double bData, double cData);
	virtual double perimeter() const override;
private:
	double a;
	double b;
	double c;
};