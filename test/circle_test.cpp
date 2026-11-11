#include "catch2/catch_all.hpp"
#include "circle.h"
#include <stdexcept>
#include <numbers>
#include <limits>
#include <memory>

constexpr double big = std::numeric_limits<double>::max();

TEST_CASE("circle: perimeter is correct for valid radius", "[circle]") {
    REQUIRE(Circle(1).perimeter() == 2 * std::numbers::pi);
    REQUIRE(Circle(2.2).perimeter() == 2 * std::numbers::pi * 2.2);
}

TEST_CASE("circle: non-positive radius is rejected", "[circle]") {
    REQUIRE_THROWS_AS(Circle(0), std::invalid_argument);
    REQUIRE_THROWS_AS(Circle(-1), std::invalid_argument);
}

TEST_CASE("circle: perimeter overflow is handled in constructor", "[circle]") {
    REQUIRE_THROWS_AS(Circle(big / 2), std::overflow_error);
    REQUIRE_THROWS_AS(Circle(big / std::numbers::pi), std::overflow_error);
}

TEST_CASE("circle: toString returns correct string representation", "[circle]") {
    REQUIRE(Circle(1).toString() == "circle 1");
    REQUIRE(Circle(0.5).toString() == "circle 0.5");
}

TEST_CASE("Circle: clone creates an equal copy", "[circle]") {
    Circle original(1);
    std::unique_ptr<Figure> copy(original.clone());

    REQUIRE(copy->perimeter() == original.perimeter());
    REQUIRE(copy->toString() == original.toString());
}

TEST_CASE("circle: clone returns a different object", "[circle]") {
    Circle original(1);
    std::unique_ptr<Figure> copy(original.clone());

    REQUIRE(copy.get() != &original);
}