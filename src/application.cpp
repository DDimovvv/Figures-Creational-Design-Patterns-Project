#include <cstdlib>
#include <iostream>
#include <filesystem>

#include "library.h"

namespace fs = std::filesystem;

void displayUsage(const char* executablePath)
{
	try {
		fs::path ep(executablePath);
		
		std::cout
			<< "Usage:\n\t"
			<< ep.filename()
			<< " <integer>\n";
	}
	catch (...) {
		std::cout << "Cannot parse path from argv[0]";
	}
}

int main(int argc, char* argv[])
{
	std::cout << 2 + 2;
}