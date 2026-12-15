#pragma once
#include <iostream>
#include <string>

class Employee {
public:
	std::string name;
	std::string position;
	int age;

	Employee(const std::string& name, const std::string& position, int age)
		: name(name), position(position), age(age) {}
};

inline std::ostream& operator<<(std::ostream& out, const Employee& e) {
	return out << e.name << ", " << e.position << ", " << e.age;
}
