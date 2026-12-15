#include "Book.h"

Book::Book(const std::string& author, const std::string& category, int pages, Status status)
	: author(author), category(category), pages(pages), status(status) {}

std::ostream& operator<<(std::ostream& out, const Book& b) {
	return out << b.author << ", " << b.category << ", " << b.pages << " pages, "
		<< (b.status == Book::Borrowed ? "borrowed" : "on the bookshelf");
}
