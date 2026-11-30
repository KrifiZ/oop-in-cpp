#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Matrix.h"

static Matrix make(int rows, int cols, const double* values)
{
	Matrix m(rows, cols);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			m(i, j) = values[i * cols + j];
		}
	}
	return m;
}

static std::string str(const Matrix& m)
{
	std::ostringstream out;
	out << m;
	return out.str();
}

static void writeFile(const char* name, const char* content)
{
	std::ofstream f(name);
	f << content;
}

static const double A[] = { 1, 2, 3, 4 };
static const double B[] = { 5, 6, 7, 8 };

void testElementAccess()
{
	Matrix m(2, 2);
	m(0, 1) = 5;
	const Matrix& cm = m;
	assert(cm(0, 1) == 5 && cm(0, 0) == 0);
}

void testCopySharesData()
{
	Matrix a(2, 2);
	{
		Matrix b(a);
		assert(a.refCount() == 2 && b.refCount() == 2);
	}
	assert(a.refCount() == 1);
}

void testAssignment()
{
	Matrix a(2, 2), b(3, 3);
	Matrix oldB = b;
	b = a;
	assert(a.refCount() == 2 && b.rows() == 2);
	assert(oldB.refCount() == 1);
}

void testSelfAssign()
{
	Matrix a = make(2, 2, A);
	Matrix& ref = a;
	a = ref;
	assert(a.refCount() == 1 && a == make(2, 2, A));
}

void testReadDoesNotDetach()
{
	Matrix a = make(2, 2, A);
	Matrix b = a;
	double x = b(0, 0);
	assert(x == 1 && a.refCount() == 2);
}

void testWriteDetaches()
{
	Matrix a = make(2, 2, A);
	Matrix b = a;
	b(0, 0) = 9;
	std::cout << "after b(0, 0) = 9: a.refCount() = " << a.refCount() << ", b.refCount() = " << b.refCount() << '\n';
	assert(a.refCount() == 1 && b.refCount() == 1);
	assert(a(0, 0) == 1 && b(0, 0) == 9);
}

void testAddSubtract()
{
	const double sum[] = { 6, 8, 10, 12 };
	const double diff[] = { -4, -4, -4, -4 };
	Matrix a = make(2, 2, A), b = make(2, 2, B);
	std::cout << "A + B =\n" << a + b;
	assert(a + b == make(2, 2, sum));
	assert(a - b == make(2, 2, diff));
}

void testMultiplication()
{
	const double left[] = { 1, 2, 3, 4, 5, 6 };
	const double right[] = { 7, 8, 9, 10, 11, 12 };
	const double expected[] = { 58, 64, 139, 154 };
	Matrix product = make(2, 3, left) * make(3, 2, right);
	std::cout << "2x3 * 3x2 =\n" << product;
	assert(product == make(2, 2, expected));
}

void testCompoundAssignDetaches()
{
	const double sum[] = { 6, 8, 10, 12 };
	Matrix a = make(2, 2, A);
	Matrix s = a;
	s += make(2, 2, B);
	assert(s == make(2, 2, sum) && a == make(2, 2, A));
}

void testEquality()
{
	assert(make(2, 2, A) == make(2, 2, A));
	assert(make(2, 2, A) != make(2, 2, B));
	assert(Matrix(2, 2) != Matrix(2, 3));
}

void testPrint()
{
	assert(str(make(2, 2, A)) == "1 2 \n3 4 \n");
}

void testReadFromFile()
{
	const double expected[] = { 1, 2, 3, 4, 5, 6 };
	writeFile("matrix_ok.txt", "2 3\n1 2 3\n4 5 6\n");
	Matrix m = Matrix::fromFile("matrix_ok.txt");
	assert(m == make(2, 3, expected));
}

void testInvalidSize()
{
	try {
		Matrix m(0, 3);
		assert(false);
	}
	catch (const InvalidSize& e) {
		std::cout << "Matrix(0, 3) -> " << e.what() << '\n';
	}
}

void testIndexOutOfRange()
{
	Matrix m(2, 2);
	try {
		m(2, 0) = 1;
		assert(false);
	}
	catch (const IndexOutOfRange& e) {
		std::cout << "m(2, 0) = 1 -> " << e.what() << '\n';
	}
}

void testDimensionMismatch()
{
	try {
		Matrix(2, 2) + Matrix(3, 3);
		assert(false);
	}
	catch (const DimensionMismatch& e) {
		std::cout << "2x2 + 3x3 -> " << e.what() << '\n';
	}
}

void testMissingFile()
{
	try {
		Matrix::fromFile("no_such_file.txt");
		assert(false);
	}
	catch (const FileError& e) {
		std::cout << "missing file -> " << e.what() << '\n';
	}
}

void testBadFormat()
{
	writeFile("matrix_bad.txt", "2 3\n1 2 x\n");
	try {
		Matrix::fromFile("matrix_bad.txt");
		assert(false);
	}
	catch (const FormatError& e) {
		std::cout << "bad format -> " << e.what() << '\n';
	}
}

int main()
{
	testElementAccess();

	testCopySharesData();
	testAssignment();
	testSelfAssign();
	testReadDoesNotDetach();
	testWriteDetaches();

	testAddSubtract();
	testMultiplication();
	testCompoundAssignDetaches();

	testEquality();
	testPrint();
	testReadFromFile();

	testInvalidSize();
	testIndexOutOfRange();
	testDimensionMismatch();
	testMissingFile();
	testBadFormat();

	std::cout << "All tests passed\n";
	return 0;
}
