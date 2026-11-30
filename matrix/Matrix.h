#pragma once
#include <iostream>
#include <stdexcept>
#include <string>

class InvalidSize : public std::invalid_argument { public: InvalidSize(const std::string& m) : std::invalid_argument(m) {} };
class DimensionMismatch : public std::invalid_argument { public: DimensionMismatch(const std::string& m) : std::invalid_argument(m) {} };
class IndexOutOfRange : public std::out_of_range { public: IndexOutOfRange(const std::string& m) : std::out_of_range(m) {} };
class FileError : public std::runtime_error { public: FileError(const std::string& m) : std::runtime_error(m) {} };
class FormatError : public std::runtime_error { public: FormatError(const std::string& m) : std::runtime_error(m) {} };

class Matrix {
	struct rcmatrix;
	rcmatrix* data;

	void check(int r, int c) const;
	double read(int r, int c) const;
	void write(int r, int c, double v);

public:
	class Cref;

	Matrix(int rows, int cols);
	Matrix(const Matrix& other);
	~Matrix();
	Matrix& operator=(const Matrix& other);

	int rows() const;
	int cols() const;
	int refCount() const;

	double operator()(int r, int c) const;
	Cref operator()(int r, int c);

	Matrix& operator+=(const Matrix& other);
	Matrix& operator-=(const Matrix& other);
	Matrix& operator*=(const Matrix& other);
	Matrix operator+(const Matrix& other) const;
	Matrix operator-(const Matrix& other) const;
	Matrix operator*(const Matrix& other) const;

	bool operator==(const Matrix& other) const;
	bool operator!=(const Matrix& other) const;

	friend std::ostream& operator<<(std::ostream& out, const Matrix& m);
	friend std::istream& operator>>(std::istream& in, Matrix& m);
	static Matrix fromFile(const std::string& path);
};

class Matrix::Cref {
	friend class Matrix;
	Matrix& m;
	int r, c;
	Cref(Matrix& mm, int rr, int cc) : m(mm), r(rr), c(cc) {}
public:
	operator double() const { return m.read(r, c); }
	Cref& operator=(double v) { m.write(r, c, v); return *this; }
	Cref& operator=(const Cref& o) { return operator=((double)o); }
};
