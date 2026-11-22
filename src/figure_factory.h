#pragma once
#include "figure.h"

class FigureFactory{
public:
	virtual Figure* create() = 0;
	virtual ~FigureFactory() = default;
};