#pragma once
#include <iostream>
#include <string>

class Employee {
public:
	std::string name;
	std::string position;
	int age;

	Employee(const std::string& name, const std::string& position, int age);
};

std::ostream& operator<<(std::ostream& out, const Employee& e);
