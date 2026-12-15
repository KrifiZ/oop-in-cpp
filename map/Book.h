#pragma once
#include <iostream>
#include <string>

class Book {
public:
	enum Status { OnShelf, Borrowed };

	std::string author;
	std::string category;
	int pages;
	Status status;

	Book(const std::string& author, const std::string& category, int pages, Status status = OnShelf);
};

std::ostream& operator<<(std::ostream& out, const Book& b);
