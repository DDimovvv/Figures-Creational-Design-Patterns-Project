#include "catch2/catch_all.hpp"
#include "stream_figure_factory.h"
#include <fstream>
#include <sstream>



TEST_CASE("StreamFigureFactory: reads figures line by line", "[stream_factory]") {
	std::istringstream in("triangle 10 20 30\ncircle 2.2\nrectangle 3 4\n");
	StreamFigureFactory factory(in);

	Figure* a(factory.create());
	Figure* b(factory.create());
	Figure* c(factory.create());

	REQUIRE(a->toString() == "triangle 10 20 30");
	REQUIRE(b->toString() == "circle 2.2");
	REQUIRE(c->toString() == "rectangle 3 4");
}

TEST_CASE("StreamFigureFactory: an empty stream has nothing to read", "[stream_factory]") {
	std::istringstream in("");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::runtime_error);
}


TEST_CASE("StreamFigureFactory: reading past the last figure fails", "[stream_factory]") {
	std::istringstream in("circle 1\n");
	StreamFigureFactory factory(in);

	Figure* figure(factory.create());
	REQUIRE_THROWS_AS(factory.create(), std::runtime_error);
}

TEST_CASE("StreamFigureFactory: can continue after an invalid line", "[stream_factory]") {
	std::istringstream in("triangle 10 abc 30\ncircle 2.2\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);

	Figure* figure(factory.create());
	REQUIRE(figure->toString() == "circle 2.2");
}

TEST_CASE("StreamFigureFactory: last line without a newline is read", "[stream_factory]") {
	std::istringstream in("circle 1");
	StreamFigureFactory factory(in);

	Figure* figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: reading continues after an unknown figure", "[stream_factory]") {
	std::istringstream in("unknown 1 2 3\ncircle 1\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);

	Figure* figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: reading continues after invalid parameters", "[stream_factory]") {
	std::istringstream in("triangle -10 20 30\ntriangle 1 2 100\ncircle 1\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);

	Figure* figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: a perimeter overflow does not end the input", "[stream_factory]") {
	std::istringstream in("triangle 1e308 1e308 1e308\ncircle 1\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::overflow_error);

	Figure* figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: a stream in a bad state is rejected", "[stream_factory]") {
	std::ifstream missing("this_file_does_not_exist.txt");

	REQUIRE_THROWS_AS(StreamFigureFactory(missing), std::invalid_argument);
}
