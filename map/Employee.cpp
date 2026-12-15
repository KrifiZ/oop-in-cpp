#include "Employee.h"

Employee::Employee(const std::string& name, const std::string& position, int age)
	: name(name), position(position), age(age) {}

std::ostream& operator<<(std::ostream& out, const Employee& e) {
	return out << e.name << ", " << e.position << ", " << e.age;
}
