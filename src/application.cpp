#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>
#include <fstream>
#include "abstract_figure_factory.h"
#include "figure_factory.h"
#include "figure.h"
#include "figure_list.h"

namespace{
	int readPositiveNumber(const std::string& prompt, const std::string& retryPrompt) {
		std::cout << prompt;
		std::string line;

		while (std::getline(std::cin, line)) {
			try {
				std::size_t idx = 0;
				int value = std::stoi(line, &idx);
				if (idx == line.size() && value >= 1) {
					return value;
				}
			}
			catch (const std::invalid_argument&) {}
			catch (const std::out_of_range&) {}
			std::cout << retryPrompt;
		}
		throw std::runtime_error("Input stream closed before a valid number was entered.");
	}

	std::unique_ptr<FigureFactory> chooseFactory() {
		AbstractFigureFactory abstractFactory;

		while (true) {
			std::string inputMethod;
			std::string filename;

			std::cout << "Enter desired input method (random, stdin, file): ";
			if (!std::getline(std::cin, inputMethod)) {
				return nullptr;
			}
			if (inputMethod == "file") {
				std::cout << "Enter file path: ";
				if (!std::getline(std::cin, filename)) {
					return nullptr;
				}
			}

			try {
				return std::unique_ptr<FigureFactory>(
					abstractFactory.createFactory(inputMethod, filename));
			}
			catch (const std::invalid_argument& e) {
				std::cerr << "Error: " << e.what() << std::endl;
			}
		}
	}

	void printMenu() {
		std::cout << "1. List all figures to STDOUT." << std::endl;
		std::cout << "2. Delete a figure from the list." << std::endl;
		std::cout << "3. Duplicate a figure in the list." << std::endl;
		std::cout << "4. Store the resulting list back into a file." << std::endl;
		std::cout << "5. Exit the program." << std::endl;
	}

	void handleRemove(FigureList& list) {
		if (!list.size()) {
			std::cout << "The list is empty." << std::endl;
			return;
		}
		int index = readPositiveNumber("Enter the position of the element you want to remove (from 1 to " + std::to_string(list.size()) + "): ", "Invalid index. Try again: ");
		try {
			list.remove(index - 1);
			std::cout << "Figure removed." << std::endl;
		}
		catch (std::out_of_range& e) {
			std::cerr << e.what() << std::endl;
		}
	}

	void handleDuplicate(FigureList& list) {
		if (!list.size()) {
			std::cout << "The list is empty." << std::endl;
			return;
		}
		int index = readPositiveNumber("Enter the position of the element you want to duplicate (from 1 to " + std::to_string(list.size()) + "): ", "Invalid index. Try again: ");
		try {
			list.duplicate(index - 1);
			std::cout << "Figure duplicated." << std::endl;
		}
		catch (std::out_of_range& e) {
			std::cerr << e.what() << std::endl;
		}
	}

	void handleSave(const FigureList& list) {
		std::cout << "Enter file path: ";
		std::string filepath;
		std::getline(std::cin, filepath);
		std::ofstream ofs(filepath);
		if (!ofs) {
			std::cerr << "Error: cannot open file for writing: " << filepath << std::endl;
			return;
		}
		list.print(ofs);
		std::cout << "Saved " << list.size() << " figure(s) to " << filepath << std::endl;
	}
}

int main()
{
	try {
		std::unique_ptr<FigureFactory> factory = chooseFactory();
		if (!factory) {
			return 1;
		}
		size_t figuresToReadCount = readPositiveNumber("Enter how many figures you want to create: ", "Invalid input. Try again: ");
		std::cout << "Enter the figures, one per line:" << std::endl;
		FigureList figures;
		figures.readFrom(*factory, figuresToReadCount);
		while (true) {
			printMenu();
			int option = 0;
			option = readPositiveNumber("Enter option: ", "Invalid input. Try again: ");
			switch (option) {
			case 1:
				figures.print(std::cout);
				break;
			case 2:
				handleRemove(figures);
				break;
			case 3:
				handleDuplicate(figures);
				break;
			case 4:
				handleSave(figures);
				break;
			case 5:
				return 0;
			default:
				std::cerr << "Invalid option." << std::endl;
			}
		}
	}
	catch (const std::exception& e) {
		std::cerr << "Fatal error: " << e.what() << std::endl;
		return 1;
	}
}