#include "catch2/catch_all.hpp"
#include "figure_list.h"
#include "stream_figure_factory.h"

namespace {
	FigureList makeList(const std::string& input, std::size_t count) {
		std::istringstream in(input);
		StreamFigureFactory factory(in);
		FigureList list;
		list.readFrom(factory, count);
		return list;
	}
}

TEST_CASE("FigureList: print writes one figure per line", "[figure_list]") {
	FigureList list = makeList("triangle 10 20 30\ncircle 2.2\n", 2);

	std::ostringstream out;
	list.print(out);

	REQUIRE(out.str() == "triangle 10 20 30\ncircle 2.2\n");
}

TEST_CASE("FigureList: print of an empty list writes nothing", "[figure_list]") {
	FigureList list;

	std::ostringstream out;
	list.print(out);

	REQUIRE(out.str().empty());
}

TEST_CASE("FigureList: remove deletes the figure at the index", "[figure_list]") {
	FigureList list = makeList("triangle 10 20 30\ncircle 2.2\nrectangle 3 4\n", 3);

	list.remove(1);

	std::ostringstream out;
	list.print(out);
	REQUIRE(list.size() == 2);
	REQUIRE(out.str() == "triangle 10 20 30\nrectangle 3 4\n");
}

TEST_CASE("FigureList: remove works for the first and the last figure", "[figure_list]") {
	FigureList list = makeList("circle 1\ncircle 2\ncircle 3\n", 3);

	list.remove(2);
	list.remove(0);

	std::ostringstream out;
	list.print(out);
	REQUIRE(out.str() == "circle 2\n");
}

TEST_CASE("FigureList: remove with an invalid index fails and changes nothing", "[figure_list]") {
	FigureList list = makeList("circle 1\ncircle 2\n", 2);

	REQUIRE_THROWS_AS(list.remove(2), std::out_of_range);
	REQUIRE_THROWS_AS(list.remove(100), std::out_of_range);
	REQUIRE(list.size() == 2);

	FigureList empty;
	REQUIRE_THROWS_AS(empty.remove(0), std::out_of_range);
}

TEST_CASE("FigureList: duplicate adds a copy at the end", "[figure_list]") {
	FigureList list = makeList("triangle 10 20 30\ncircle 2.2\n", 2);

	list.duplicate(0);

	std::ostringstream out;
	list.print(out);
	REQUIRE(list.size() == 3);
	REQUIRE(out.str() == "triangle 10 20 30\ncircle 2.2\ntriangle 10 20 30\n");
}

TEST_CASE("FigureList: a duplicate is independent from the original", "[figure_list]") {
	FigureList list = makeList("circle 1\ncircle 2\n", 2);

	list.duplicate(0);
	list.remove(0);

	std::ostringstream out;
	list.print(out);
	REQUIRE(out.str() == "circle 2\ncircle 1\n");
}

TEST_CASE("FigureList: duplicating the last figure works", "[figure_list]") {
	FigureList list = makeList("circle 1\ncircle 2\n", 2);

	list.duplicate(1);

	std::ostringstream out;
	list.print(out);
	REQUIRE(out.str() == "circle 1\ncircle 2\ncircle 2\n");
}

TEST_CASE("FigureList: duplicate with an invalid index fails and changes nothing", "[figure_list]") {
	FigureList list = makeList("circle 1\n", 1);

	REQUIRE_THROWS_AS(list.duplicate(1), std::out_of_range);
	REQUIRE(list.size() == 1);
}