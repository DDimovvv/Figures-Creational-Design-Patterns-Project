#include <cstdlib>
#include <iostream>
#include <filesystem>
#include <string>
#include <sstream>

int main()
{
	double a = 10;

	std::ostringstream out;

	out << "Triangle" << ' ' <<  a;

	std::cout << out.str();

	return 0;
}