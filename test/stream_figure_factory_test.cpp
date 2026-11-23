#include "catch2/catch_all.hpp"
#include "stream_figure_factory.h"
#include <fstream>
#include <sstream>
#include <memory>



TEST_CASE("StreamFigureFactory: reads figures line by line", "[stream_factory]") {
	std::istringstream in("triangle 10 20 30\ncircle 2.2\nrectangle 3 4\n");
	StreamFigureFactory factory(in);

	std::unique_ptr<Figure> a(factory.create());
	std::unique_ptr<Figure> b(factory.create());
	std::unique_ptr<Figure> c(factory.create());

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

	std::unique_ptr<Figure> figure(factory.create());
	REQUIRE_THROWS_AS(factory.create(), std::runtime_error);
}

TEST_CASE("StreamFigureFactory: can continue after an invalid line", "[stream_factory]") {
	std::istringstream in("triangle 10 abc 30\ncircle 2.2\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);

	std::unique_ptr<Figure> figure(factory.create());
	REQUIRE(figure->toString() == "circle 2.2");
}

TEST_CASE("StreamFigureFactory: last line without a newline is read", "[stream_factory]") {
	std::istringstream in("circle 1");
	StreamFigureFactory factory(in);

	std::unique_ptr<Figure> figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: reading continues after an unknown figure", "[stream_factory]") {
	std::istringstream in("unknown 1 2 3\ncircle 1\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);

	std::unique_ptr<Figure> figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: reading continues after invalid parameters", "[stream_factory]") {
	std::istringstream in("triangle -10 20 30\ntriangle 1 2 100\ncircle 1\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);

	std::unique_ptr<Figure> figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: a perimeter overflow does not end the input", "[stream_factory]") {
	std::istringstream in("triangle 1e308 1e308 1e308\ncircle 1\n");
	StreamFigureFactory factory(in);

	REQUIRE_THROWS_AS(factory.create(), std::overflow_error);

	std::unique_ptr<Figure> figure(factory.create());
	REQUIRE(figure->toString() == "circle 1");
}

TEST_CASE("StreamFigureFactory: a stream in a bad state is rejected", "[stream_factory]") {
	std::ifstream missing("this_file_does_not_exist.txt");

	REQUIRE_THROWS_AS(StreamFigureFactory(missing), std::invalid_argument);
}

TEST_CASE("StreamFigureFactory: owns a stream passed as unique_ptr", "[stream_factory]") {
	std::unique_ptr<std::istringstream> stream = std::make_unique<std::istringstream>("circle 1\ncircle 2\n");
	StreamFigureFactory factory(std::move(stream));

	std::unique_ptr<Figure> a(factory.create());
	std::unique_ptr<Figure> b(factory.create());
	REQUIRE(a->toString() == "circle 1");
	REQUIRE(b->toString() == "circle 2");
}

std::unique_ptr<FigureFactory> makeFactoryFromTemporaryStream() {
	auto stream = std::make_unique<std::istringstream>("triangle 10 20 30\n");
	return std::make_unique<StreamFigureFactory>(std::move(stream));
}

TEST_CASE("StreamFigureFactory: the owned stream outlives its creator", "[stream_factory]") {
	auto factory = makeFactoryFromTemporaryStream();

	std::unique_ptr<Figure> figure(factory->create());
	REQUIRE(figure->toString() == "triangle 10 20 30");
}


TEST_CASE("StreamFigureFactory: a null owned stream is rejected", "[stream_factory]") {
	REQUIRE_THROWS_AS(StreamFigureFactory(std::unique_ptr<std::istream>()),
		std::invalid_argument);
}

TEST_CASE("StreamFigureFactory: an owned stream in a bad state is rejected", "[stream_factory]") {
	std::unique_ptr<std::ifstream> stream = std::make_unique<std::ifstream>("this_file_does_not_exist.txt");

	REQUIRE_THROWS_AS(StreamFigureFactory(std::move(stream)), std::invalid_argument);
}