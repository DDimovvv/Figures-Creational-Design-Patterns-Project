#include "stream_figure_factory.h"
#include "string_to_figure.h"
#include <string>
#include <stdexcept>

StreamFigureFactory::StreamFigureFactory(std::istream& isData) : is(isData){
	if (!(is)) {
		throw std::invalid_argument("invalid stream");
	}
}

Figure* StreamFigureFactory::create() {
	std::string representation;
	if (!(std::getline(is, representation))) {
		throw std::runtime_error("invalid stream state");
	}
	return converter.createFrom(representation);
}