#include "figure_register.h"
#include <stdexcept>

FigureRegister& FigureRegister::instance(){
	static FigureRegister registry;
	return registry;
}

bool FigureRegister::add(const std::string& name, size_t paramsCount, Creator creator) {
	entries[name] = Entry{ paramsCount, std::move(creator) };
	return true;
}

const FigureRegister::Entry& FigureRegister::get(const std::string& name) const{
	auto it = entries.find(name);
	if (it == entries.end()) {
		throw std::invalid_argument("Unknown figure: " + name);
	}
	return it->second;
}

std::vector<std::string> FigureRegister::names() const {
	std::vector<std::string> result;
	for (const auto& pair : entries) {
		result.push_back(pair.first);
	}
	return result;
}