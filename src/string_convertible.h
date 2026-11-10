#pragma once

#include <string>

class StringConvertible {
public:
	virtual std::string toString() const = 0;
	virtual ~StringConvertible() = default;
};