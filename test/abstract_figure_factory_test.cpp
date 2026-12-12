#include "catch2/catch_all.hpp"

#include "abstract_figure_factory.h"
#include <iostream>
#include <memory>
#include <fstream>
#include <sstream>
#include <filesystem>

class CinRedirect {
public:
	explicit CinRedirect(std::istream& replacement)
		: original(std::cin.rdbuf(replacement.rdbuf())) {
	}
	CinRedirect(const CinRedirect&) = delete;
	CinRedirect& operator=(const CinRedirect&) = delete;
	~CinRedirect() { std::cin.rdbuf(original); }
private:
	std::streambuf* original;
};

class TempFile {
public:
	explicit TempFile(const std::string& content)
		: path(std::filesystem::temp_directory_path() / "abstract_factory_test.txt") {
		std::ofstream out(path);
		out << content;
	}
	TempFile(const TempFile&) = delete;
	TempFile& operator=(const TempFile&) = delete;
	~TempFile() { std::filesystem::remove(path); }
private:
	std::filesystem::path path;
};


TEST_CASE("AbstractFigureFactory: random creates a working factory", "[abstract_factory]") {
	AbstractFigureFactory abstractFactory;
	std::unique_ptr<FigureFactory> factory(abstractFactory.createFactory("random"));

	std::unique_ptr<Figure> figure(factory->create());
	REQUIRE(figure->perimeter() > 0);
}

TEST_CASE("AbstractFigureFactory: stdin reads from standard input", "[abstract_factory]") {
	std::istringstream fakeInput("triangle 10 20 30\ncircle 2.2\n");
	CinRedirect redirect(fakeInput);

	AbstractFigureFactory abstractFactory;
	std::unique_ptr<FigureFactory> factory(abstractFactory.createFactory("stdin"));

	std::unique_ptr<Figure> a(factory->create());
	std::unique_ptr<Figure> b(factory->create());
	REQUIRE(a->toString() == "triangle 10 20 30");
	REQUIRE(b->toString() == "circle 2.2");
}

TEST_CASE("AbstractFigureFactory: a missing file is rejected", "[abstract_factory]") {
	AbstractFigureFactory abstractFactory;

	REQUIRE_THROWS_AS(abstractFactory.createFactory("file", "no_such_file.txt"),
		std::invalid_argument);
}

TEST_CASE("AbstractFigureFactory: file without a path is rejected", "[abstract_factory]") {
	AbstractFigureFactory abstractFactory;

	REQUIRE_THROWS_AS(abstractFactory.createFactory("file"), std::invalid_argument);
}

TEST_CASE("AbstractFigureFactory: unknown and empty types are rejected", "[abstract_factory]") {
	AbstractFigureFactory abstractFactory;

	REQUIRE_THROWS_AS(abstractFactory.createFactory("unknown"), std::invalid_argument);
	REQUIRE_THROWS_AS(abstractFactory.createFactory(""), std::invalid_argument);
}
