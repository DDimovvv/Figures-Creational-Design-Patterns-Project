#include "catch2/catch_all.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "figure_register.h"

TEST_CASE("FigureRegister: cannot be copied or created directly", "[registry]") {
	STATIC_REQUIRE_FALSE(std::is_copy_constructible_v<FigureRegister>);
	STATIC_REQUIRE_FALSE(std::is_copy_assignable_v<FigureRegister>);
	STATIC_REQUIRE_FALSE(std::is_default_constructible_v<FigureRegister>);
}

TEST_CASE("FigureRegister: every figure reports its parameter count", "[registry]") {
	const FigureRegister& registry = FigureRegister::instance();

	REQUIRE(registry.get("triangle").paramCount == 3);
	REQUIRE(registry.get("circle").paramCount == 1);
	REQUIRE(registry.get("rectangle").paramCount == 2);
}

TEST_CASE("FigureRegister: get rejects unknown names", "[registry]") {
	const FigureRegister& registry = FigureRegister::instance();

	REQUIRE_THROWS_AS(registry.get("unknown"), std::invalid_argument);
	REQUIRE_THROWS_AS(registry.get(""), std::invalid_argument);
}

TEST_CASE("FigureRegister: names are case-sensitive", "[registry]") {
	const FigureRegister& registry = FigureRegister::instance();

	REQUIRE_THROWS_AS(registry.get("Triangle"), std::invalid_argument);
	REQUIRE_THROWS_AS(registry.get("CIRCLE"), std::invalid_argument);
}

TEST_CASE("FigureRegister: creators build the correct figures", "[registry]") {
	const FigureRegister& registry = FigureRegister::instance();

	auto triangle = registry.get("triangle").create({ 10, 20, 30 });
	REQUIRE(triangle->toString() == "triangle 10 20 30");
	REQUIRE(triangle->perimeter() == 60);

	auto circle = registry.get("circle").create({ 2.2 });
	REQUIRE(circle->toString() == "circle 2.2");

	auto rectangle = registry.get("rectangle").create({ 3, 4 });
	REQUIRE(rectangle->toString() == "rectangle 3 4");
	REQUIRE(rectangle->perimeter() == 14);
}

TEST_CASE("FigureRegister: creators pass invalid values to the constructors", "[registry]") {
	const FigureRegister& registry = FigureRegister::instance();

	REQUIRE_THROWS_AS(registry.get("triangle").create({ -10, 20, 30 }), std::invalid_argument);
	REQUIRE_THROWS_AS(registry.get("triangle").create({ 1, 2, 100 }), std::invalid_argument);
	REQUIRE_THROWS_AS(registry.get("circle").create({ 0 }), std::invalid_argument);
	REQUIRE_THROWS_AS(registry.get("rectangle").create({ 5, -1 }), std::invalid_argument);
}

TEST_CASE("FigureRegister: names() reflects the registered figures", "[registry]") {
	const FigureRegister& registry = FigureRegister::instance();

	for (const std::string& name : registry.names()) {
		REQUIRE_NOTHROW(registry.get(name));
	}
}