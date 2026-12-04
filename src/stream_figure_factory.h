#pragma once

#include "string_to_figure.h"
#include "figure_factory.h"
#include <iostream>
#include <memory>

class StreamFigureFactory : public FigureFactory {
public:
	explicit StreamFigureFactory(std::istream& isData);
	explicit StreamFigureFactory(std::unique_ptr<std::istream>);
	virtual std::unique_ptr<Figure> create() override;
private:
	std::unique_ptr<std::istream> owned;
	std::istream& is;
	StringToFigure converter;
};