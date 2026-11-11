#include "catch2/catch_all.hpp"
#include "triangle.h"
#include <stdexcept>
#include <limits>

constexpr double big = std::numeric_limits<double>::max();

TEST_CASE("triangle: perimeter is correct for valid sides") {
	REQUIRE(Triangle(10, 20, 30).perimeter() == 60);
	REQUIRE(Triangle(1.5, 2.5, 3.5).perimeter() == 7.5);
}

TEST_CASE("triangle: order of the sides does not matter") {
	REQUIRE(Triangle(10, 20, 30).perimeter() == Triangle(20, 30, 10).perimeter());
	REQUIRE(Triangle(10, 20, 30).perimeter() == Triangle(30, 10, 20).perimeter());
}

TEST_CASE("triangle: non-positive sides are rejected", "[triangle]") {
	REQUIRE_THROWS_AS(Triangle(-10, 20, 30), std::invalid_argument);
	REQUIRE_THROWS_AS(Triangle(10, -20, 30), std::invalid_argument);
	REQUIRE_THROWS_AS(Triangle(10, 20, -30), std::invalid_argument);
	REQUIRE_THROWS_AS(Triangle(0, 20, 30), std::invalid_argument);
	REQUIRE_THROWS_AS(Triangle(10, 0, 30), std::invalid_argument);
	REQUIRE_THROWS_AS(Triangle(10, 20, 0), std::invalid_argument);
}

TEST_CASE("triangle: sides violating the triangle inequality are rejected", "[triangle]") {
	REQUIRE_THROWS_AS(Triangle(100, 1, 2), std::invalid_argument);
	REQUIRE_THROWS_AS(Triangle(1, 100, 2), std::invalid_argument);
	REQUIRE_THROWS_AS(Triangle(1, 2, 100), std::invalid_argument);
}

TEST_CASE("triangle: perimeter overflow handled in constructor", "[triangle]") {
	REQUIRE_THROWS_AS(Triangle(big, big, big), std::overflow_error);
	REQUIRE_THROWS_AS(Triangle(big, big, 1), std::overflow_error);
}

TEST_CASE("triangle: toString returns correct string representation", "[triangle]") {
	REQUIRE(Triangle(10, 20, 30).toString() == "triangle 10 20 30");
	REQUIRE(Triangle(1.5, 2.5, 3.5).toString() == "triangle 1.5 2.5 3.5");
}

TEST_CASE("triangle: to_string preserves the order of the sides", "[triangle]") {
	REQUIRE(Triangle(30, 10, 20).toString() == "triangle 30 10 20");
	REQUIRE(Triangle(20, 30, 10).toString() == "triangle 20 30 10");
}

TEST_CASE("triangle: clone creates an equal copy", "[triangle]") {
	Triangle original(10, 20, 30);
	std::unique_ptr<Figure> copy(original.clone());

	REQUIRE(copy->perimeter() == original.perimeter());
	REQUIRE(copy->toString() == original.toString());
}

TEST_CASE("triangle: clone returns a different object", "[triangle]") {
	Triangle original(10, 20, 30);
	std::unique_ptr<Figure> copy(original.clone());

	REQUIRE(copy.get() != &original);
}