#pragma once

#include <iostream>
#include <vector>
#include <memory>
#include "figure.h"
#include"figure_factory.h"

class FigureList {
public:
	void readFrom(FigureFactory& factory, std::size_t count);
	void print(std::ostream& os) const;
	void remove(std::size_t index);
	void duplicate(std::size_t index);
	std::size_t size() const;
private:
	std::vector<std::unique_ptr<Figure>> figures;
};