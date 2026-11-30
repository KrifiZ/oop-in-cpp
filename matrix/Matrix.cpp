#include "Matrix.h"
#include <fstream>

struct Matrix::rcmatrix {
	double** m;
	int rows, cols;
	int n;

	rcmatrix(int r, int c) : rows(r), cols(c), n(1) {
		m = new double*[rows];
		m[0] = new double[rows * cols]();
		for (int i = 1; i < rows; i++) {
			m[i] = m[i - 1] + cols;
		}
	}
	~rcmatrix() {
		delete[] m[0];
		delete[] m;
	}
	rcmatrix* detach() {
		if (n == 1) {
			return this;
		}
		rcmatrix* t = new rcmatrix(rows, cols);
		for (int i = 0; i < rows * cols; i++) {
			t->m[0][i] = m[0][i];
		}
		n--;
		return t;
	}
	rcmatrix(const rcmatrix&) = delete;
	rcmatrix& operator=(const rcmatrix&) = delete;
};

Matrix::Matrix(int rows, int cols) {
	if (rows <= 0 || cols <= 0) {
		throw InvalidSize("rows and cols must be > 0");
	}
	data = new rcmatrix(rows, cols);
}

Matrix::Matrix(const Matrix& other) {
	other.data->n++;
	data = other.data;
}

Matrix::~Matrix() {
	if (--data->n == 0) {
		delete data;
	}
}

Matrix& Matrix::operator=(const Matrix& other) {
	other.data->n++;
	if (--data->n == 0) {
		delete data;
	}
	data = other.data;
	return *this;
}

int Matrix::rows() const { return data->rows; }
int Matrix::cols() const { return data->cols; }
int Matrix::refCount() const { return data->n; }

void Matrix::check(int r, int c) const {
	if (r < 0 || r >= data->rows || c < 0 || c >= data->cols) {
		throw IndexOutOfRange("index (" + std::to_string(r) + ", " + std::to_string(c) + ") out of range");
	}
}

double Matrix::read(int r, int c) const { return data->m[r][c]; }

void Matrix::write(int r, int c, double v) {
	data = data->detach();
	data->m[r][c] = v;
}

double Matrix::operator()(int r, int c) const {
	check(r, c);
	return read(r, c);
}

Matrix::Cref Matrix::operator()(int r, int c) {
	check(r, c);
	return Cref(*this, r, c);
}

Matrix& Matrix::operator+=(const Matrix& other) {
	if (rows() != other.rows() || cols() != other.cols()) {
		throw DimensionMismatch("matrices must have the same dimensions");
	}
	data = data->detach();
	for (int i = 0; i < rows(); i++) {
		for (int j = 0; j < cols(); j++) {
			data->m[i][j] += other.data->m[i][j];
		}
	}
	return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
	if (rows() != other.rows() || cols() != other.cols()) {
		throw DimensionMismatch("matrices must have the same dimensions");
	}
	data = data->detach();
	for (int i = 0; i < rows(); i++) {
		for (int j = 0; j < cols(); j++) {
			data->m[i][j] -= other.data->m[i][j];
		}
	}
	return *this;
}

Matrix Matrix::operator*(const Matrix& other) const {
	if (cols() != other.rows()) {
		throw DimensionMismatch("cols of left must equal rows of right");
	}

	Matrix result(rows(), other.cols());

	for (int i = 0; i < rows(); i++) {
		for (int j = 0; j < other.cols(); j++) {
			for (int k = 0; k < cols(); k++) {
				result.data->m[i][j] += data->m[i][k] * other.data->m[k][j];
			}
		}
	}
	return result;
}

Matrix& Matrix::operator*=(const Matrix& other) {
	return *this = *this * other;
}

Matrix Matrix::operator+(const Matrix& other) const { return Matrix(*this) += other; }
Matrix Matrix::operator-(const Matrix& other) const { return Matrix(*this) -= other; }

bool Matrix::operator==(const Matrix& other) const {
	if (data == other.data) {
		return true;
	}

	if (rows() != other.rows() || cols() != other.cols()) {
		return false;
	}

	for (int i = 0; i < rows(); i++) {
		for (int j = 0; j < cols(); j++) {
			if (data->m[i][j] != other.data->m[i][j]) {
				return false;
			}
		}
	}
	return true;
}

bool Matrix::operator!=(const Matrix& other) const { return !(*this == other); }

std::ostream& operator<<(std::ostream& out, const Matrix& m) {
	for (int i = 0; i < m.rows(); i++) {
		for (int j = 0; j < m.cols(); j++) {
			out << m.data->m[i][j] << " ";
		}
		out << "\n";
	}
	return out;
}

std::istream& operator>>(std::istream& in, Matrix& m) {
	int r, c;
	if (!(in >> r >> c)) {
		throw FormatError("cannot read matrix size");
	}

	Matrix tmp(r, c);
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			if (!(in >> tmp.data->m[i][j])) {
				throw FormatError("not enough values or not a number");
			}
		}
	}
	m = tmp;
	return in;
}

Matrix Matrix::fromFile(const std::string& path) {
	std::ifstream f(path);
	if (!f) {
		throw FileError("cannot open file: " + path);
	}
	Matrix m(1, 1);
	f >> m;
	return m;
}
