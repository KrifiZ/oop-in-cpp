#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "Book.h"
#include "Employee.h"
#include "Map.h"

typedef unsigned int ID;
typedef Map<ID, Employee> Database;
typedef Map<std::string, Book> BookMap;

template <typename T>
static std::string str(const T& value)
{
	std::ostringstream out;
	out << value;
	return out.str();
}

void addEmployees(Database& database)
{
	database.add(761028073, Employee("Jan Kowalski", "salesman", 28));
	database.add(510212881, Employee("Adam Nowak", "storekeeper", 54));
	database.add(730505129, Employee("Anna Zaradna", "secretary", 32));
}

void modifyEmployees(Database& database)
{
	Employee* employeePtr;

	employeePtr = database.find(510212881);
	employeePtr->position = "salesman";

	employeePtr = database.find(761028073);
	employeePtr->age = 29;
}

static BookMap makeLibrary()
{
	BookMap m;
	m.add("Lalka", Book("Boleslaw Prus", "novel", 680));
	m.add("Solaris", Book("Stanislaw Lem", "science fiction", 340));
	m.add("Pan Tadeusz", Book("Adam Mickiewicz", "epic poem", 376, Book::Borrowed));
	return m;
}

// The course's example with asserts added after every printed result.
void testCourseExample()
{
	const std::string original =
		"761028073: Jan Kowalski, salesman, 28\n"
		"510212881: Adam Nowak, storekeeper, 54\n"
		"730505129: Anna Zaradna, secretary, 32\n";
	const std::string modified =
		"761028073: Jan Kowalski, salesman, 29\n"
		"510212881: Adam Nowak, salesman, 54\n"
		"730505129: Anna Zaradna, secretary, 32\n"
		"830505432: Ewa Nowak, charwoman, 43\n";

	Database database;
	addEmployees(database);

	Database newDatabase = database;
	newDatabase.add(830505432, Employee("Ewa Nowak", "charwoman", 43));
	modifyEmployees(newDatabase);

	std::cout << "Original database:\n" << database << '\n';
	assert(str(database) == original);

	std::cout << "Modified database:\n" << newDatabase << '\n';
	assert(str(newDatabase) == modified);

	database = newDatabase;

	std::cout << "Database after the assignment:\n" << database << '\n';
	assert(str(database) == modified);
}

void testEmployeeDuplicateKey()
{
	Database m;
	addEmployees(m);
	const std::string before = str(m);
	bool thrown = false;
	try {
		m.add(510212881, Employee("Somebody Else", "manager", 40));
	}
	catch (const std::invalid_argument& e) {
		thrown = true;
		std::cout << "add existing ID -> " << e.what() << '\n';
	}
	assert(thrown && str(m) == before);
}

void testEmployeeMissingKey()
{
	Database m;
	addEmployees(m);
	const std::string before = str(m);
	assert(m.find(1) == nullptr);
	assert(str(m) == before);
}

void testEmptyMap()
{
	Database m;
	Database copy = m;
	assert(m.find(1) == nullptr && str(m) == "" && str(copy) == "");
}

void testAssignmentIsIndependent()
{
	Database a, b;
	addEmployees(a);
	b.add(1, Employee("Old Person", "driver", 60));
	b = a;
	assert(str(b) == str(a) && b.find(1) == nullptr);

	b.find(761028073)->age = 99;
	b.add(2, Employee("New Person", "driver", 20));
	assert(a.find(761028073)->age == 28 && a.find(2) == nullptr);
}

void testSelfAssign()
{
	Database m;
	addEmployees(m);
	const std::string before = str(m);
	Database& ref = m;
	m = ref;
	assert(str(m) == before);
}

void testBookFind()
{
	BookMap library = makeLibrary();
	std::cout << "Library:\n" << library;

	Book* b = library.find("Solaris");
	assert(b != nullptr && b->author == "Stanislaw Lem" && b->category == "science fiction");
	assert(b->pages == 340 && b->status == Book::OnShelf);
	assert(library.find("Pan Tadeusz")->status == Book::Borrowed);
}

void testBookPrint()
{
	assert(str(makeLibrary()) ==
		"Lalka: Boleslaw Prus, novel, 680 pages, on the bookshelf\n"
		"Solaris: Stanislaw Lem, science fiction, 340 pages, on the bookshelf\n"
		"Pan Tadeusz: Adam Mickiewicz, epic poem, 376 pages, borrowed\n");
}

void testBookBorrowAndReturn()
{
	BookMap library = makeLibrary();
	library.find("Lalka")->status = Book::Borrowed;
	library.find("Pan Tadeusz")->status = Book::OnShelf;
	std::cout << "After borrowing Lalka and returning Pan Tadeusz:\n" << library;
	assert(library.find("Lalka")->status == Book::Borrowed);
	assert(library.find("Pan Tadeusz")->status == Book::OnShelf);
	assert(library.find("Solaris")->status == Book::OnShelf);
}

void testBookDuplicateTitle()
{
	BookMap library = makeLibrary();
	const std::string before = str(library);
	bool thrown = false;
	try {
		library.add("Solaris", Book("Somebody Else", "poetry", 10));
	}
	catch (const std::invalid_argument& e) {
		thrown = true;
		std::cout << "add existing title -> " << e.what() << '\n';
	}
	assert(thrown && str(library) == before);
}

void testBookMissingTitle()
{
	BookMap library = makeLibrary();
	assert(library.find("No Such Book") == nullptr);
	assert(library.find("solaris") == nullptr);
}

int main()
{
	testCourseExample();
	testEmployeeDuplicateKey();
	testEmployeeMissingKey();

	testEmptyMap();
	testAssignmentIsIndependent();
	testSelfAssign();

	testBookFind();
	testBookPrint();
	testBookBorrowAndReturn();
	testBookDuplicateTitle();
	testBookMissingTitle();

	std::cout << "All tests passed\n";
	return 0;
}
