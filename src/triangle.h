#pragma once

#include "figure.h"
#include <string>

class Triangle : public Figure{
public:
	Triangle(double aData, double bData, double cData);
	virtual double perimeter() const override;
	virtual std::string toString() const override;
	virtual Figure* clone() const override;
private:
	double a;
	double b;
	double c;
};