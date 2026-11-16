#include "catch2/catch_all.hpp"
#include "string_to_figure.h"
#include "stdexcept"

TEST_CASE("StringToFigure: valid representations", "[string_to_figure]") {
	StringToFigure factory;

	REQUIRE(factory.createFrom("triangle 10 20 30")->toString() == "triangle 10 20 30");
	REQUIRE(factory.createFrom("circle 2.2")->toString() == "circle 2.2");
	REQUIRE(factory.createFrom("rectangle 3 4")->toString() == "rectangle 3 4");
}

TEST_CASE("StringToFigure: the figure has the correct perimeter", "[string_to_figure]") {
	StringToFigure factory;

	REQUIRE(factory.createFrom("triangle 10 20 30")->perimeter() == 60);
	REQUIRE(factory.createFrom("rectangle 3 4")->perimeter() == 14);
}

TEST_CASE("StringToFigure: empty and unknown input is rejected", "[string_to_figure]") {
	StringToFigure factory;

	REQUIRE_THROWS_AS(factory.createFrom(""), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("   "), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("unknown 10 20 30"), std::invalid_argument);
}

TEST_CASE("StringToFigure: missing parameters are rejected", "[string_to_figure]") {
	StringToFigure factory;

	REQUIRE_THROWS_AS(factory.createFrom("triangle"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("triangle 10 20"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("circle"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("rectangle 3"), std::invalid_argument);
}

TEST_CASE("StringToFigure: bad format parameters are rejected", "[string_to_figure]") {
	StringToFigure factory;

	REQUIRE_THROWS_AS(factory.createFrom("triangle 10 abc 30"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("circle 2.2.2"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("circle 5x"), std::invalid_argument);
}

TEST_CASE("StringToFigure: too many parameters are rejected", "[string_to_figure]") {
	StringToFigure factory;

	REQUIRE_THROWS_AS(factory.createFrom("triangle 10 20 30 40"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("circle 1 2"), std::invalid_argument);
}

TEST_CASE("StringToFigure: invalid values are rejected by the constructors", "[string_to_figure]") {
	StringToFigure factory;

	REQUIRE_THROWS_AS(factory.createFrom("triangle -10 20 30"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("triangle 1 2 100"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("circle 0"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("rectangle 5 -1"), std::invalid_argument);
	REQUIRE_THROWS_AS(factory.createFrom("triangle 1e308 1e308 1e308"), std::overflow_error);
}