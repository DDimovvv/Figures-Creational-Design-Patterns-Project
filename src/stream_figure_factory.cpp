#include "stream_figure_factory.h"
#include "string_to_figure.h"
#include <string>
#include <stdexcept>

std::istream& dereference(const std::unique_ptr<std::istream>& stream) {
	if (!stream) {
		throw std::invalid_argument("null stream");
	}
	return *stream;
}

StreamFigureFactory::StreamFigureFactory(std::istream& isData)
	: owned(), is(isData) {
	if (!is) {
		throw std::invalid_argument("invalid stream");
	}
}

StreamFigureFactory::StreamFigureFactory(std::unique_ptr<std::istream> isData)
	: owned(std::move(isData)), is(dereference(owned)) {
	if (!is) {
		throw std::invalid_argument("invalid stream");
	}
}

std::unique_ptr <Figure> StreamFigureFactory::create() {
	std::string representation;
	if (!(std::getline(is, representation))) {
		throw std::runtime_error("invalid stream state");
	}
	return converter.createFrom(representation);
}