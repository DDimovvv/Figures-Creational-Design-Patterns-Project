#pragma once

#include "figure.h"

class Circle : public Figure {
public:
	Circle(double rData);
	virtual double perimeter() const override;
private:
	double r;
};