#pragma once

#include "figure.h"
#include <vector>
#include <functional>
#include <map>
#include <memory>

class FigureRegister {
public:
	using Creator = std::function<std::unique_ptr<Figure>(const std::vector<double>&)>;

	struct Entry {
		std::size_t paramCount;
		Creator create;
	};

	static FigureRegister& instance();
	FigureRegister(const FigureRegister&) = delete;
	FigureRegister& operator=(const FigureRegister&) = delete;
	bool add(const std::string& name, std::size_t paramCount, Creator creator);
	const Entry& get(const std::string& name) const;
	std::vector<std::string> names() const;

private:
	FigureRegister() = default;

	std::map<std::string, Entry> entries;
};