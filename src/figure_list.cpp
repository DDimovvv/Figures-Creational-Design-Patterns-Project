#include "figure_list.h"
#include <sstream>
#include <stdexcept>

void FigureList::readFrom(FigureFactory& factory, std::size_t count){
	while (figures.size() < count) {
		try {
			figures.push_back(std::unique_ptr<Figure>(factory.create()));
		}
		catch (const std::invalid_argument& e) {
			std::cerr << "Invalid input: " << e.what() << '\n';
		}
		catch (const std::overflow_error& e) {         
			std::cerr << "Invalid input: " << e.what() << '\n';
		}
		catch (const std::runtime_error&) {
			std::cerr << "Input ended after reading " << figures.size() << " figure(s)\n";
			break;
		}
	}
}

void FigureList::print(std::ostream& os) const{
	for (size_t i = 0; i < figures.size(); ++i) {
		os << figures[i]->toString() << std::endl;
	}
}

void FigureList::remove(std::size_t index) {
	if (index >= figures.size()) {
		throw std::out_of_range("Invalid index");
	}
	figures.erase(figures.begin() + index);
}

void FigureList::duplicate(std::size_t index) {
	if (index >= figures.size()) {
		throw std::out_of_range("Invalid index");
	}
	figures.push_back(std::unique_ptr<Figure>(figures[index]->clone()));
}

std::size_t FigureList::size() const{
	return figures.size();
}