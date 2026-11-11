#include "catch2/catch_all.hpp"
#include "rectangle.h"
#include <stdexcept>
#include <limits>

constexpr double big = std::numeric_limits<double>::max();

TEST_CASE("rectangle: perimeter is correct for valid sides", "[rectangle]") {
    REQUIRE(Rectangle(10, 20).perimeter() == 60.0);
    REQUIRE(Rectangle(1.5, 2.5).perimeter() == 8.0);
}

TEST_CASE("rectangle: order of the sides does not matter", "[rectangle]") {
    REQUIRE(Rectangle(10, 20).perimeter() == Rectangle(20, 10).perimeter());
}

TEST_CASE("rectangle: non-positive sides are rejected", "[rectangle]") {
    REQUIRE_THROWS_AS(Rectangle(-10, 20), std::invalid_argument);
    REQUIRE_THROWS_AS(Rectangle(10, -20), std::invalid_argument);
    REQUIRE_THROWS_AS(Rectangle(0, 20), std::invalid_argument);
    REQUIRE_THROWS_AS(Rectangle(10, 0), std::invalid_argument);
}

TEST_CASE("rectangle: perimeter overflow is handled in constructor","[rectangle]") {
    REQUIRE_THROWS_AS(Rectangle(big, big), std::overflow_error);
    REQUIRE_THROWS_AS(Rectangle(big, 1), std::overflow_error);
}

TEST_CASE("rectangle: toString returns correct string representation", "[rectangle]") {
    REQUIRE(Rectangle(10, 20).toString() == "rectangle 10 20");
    REQUIRE(Rectangle(1.5, 2.5).toString() == "rectangle 1.5 2.5");
}

TEST_CASE("rectangle: to_string preserves the order of the sides", "[rectangle]") {
    REQUIRE(Rectangle(10, 20).toString() == "rectangle 10 20");
    REQUIRE(Rectangle(20, 10).toString() == "rectangle 20 10");
}

TEST_CASE("rectangle: clone creates an equal copy", "[rectangle]") {
    Rectangle original(10, 20);
    std::unique_ptr<Figure> copy(original.clone());

    REQUIRE(copy->perimeter() == original.perimeter());
    REQUIRE(copy->toString() == original.toString());
}

TEST_CASE("rectangle: clone returns a different object", "[rectangle]") {
    Rectangle original(10, 20);
    std::unique_ptr<Figure> copy(original.clone());

    REQUIRE(copy.get() != &original);
}