#include <iostream>
#include <limits>
#include <stdexcept>
#include "matrix.hpp"

Matrix::Matrix(int rows, int cols) : rows(rows), cols(cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }

    if (rows > std::numeric_limits<int>::max() / cols) {
        throw std::overflow_error("Matrix size overflow");
    }

    data.resize(rows * cols);
}

Matrix::Matrix(Matrix&& other) noexcept
    : data(std::move(other.data)),
      rows(other.rows),
      cols(other.cols)
{
    other.rows = 0;
    other.cols = 0;
}

Matrix& Matrix::operator=(Matrix&& other) noexcept {
    if (this != &other) {
        data = std::move(other.data);

        rows = other.rows;
        cols = other.cols;

        other.rows = 0;
        other.cols = 0;
    }

    return *this;
}



int Matrix::get(int row, int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("Invalid matrix index");
    }

    return data.at(row * cols + col);
}

void Matrix::set(int row, int col, int value) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("Invalid matrix index");
    }

    data.at(row * cols + col) = value;
}

void Matrix::read() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int value;

            if (!(std::cin >> value)) {
                throw std::runtime_error("Invalid matrix input");
            }

            set(i, j, value);
        }
    }
}

long long Matrix::sum() const {
    long long total = 0;

    for (int value : data) {
        total += value;
    }

    return total;
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    Matrix result(rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.set(i, j, get(i, j) + other.get(i, j));
        }
    }

    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrix dimensions must match for subtraction");
    }

    Matrix result(rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.set(i, j, get(i, j) - other.get(i, j));
        }
    }

    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols != other.rows) {
        throw std::invalid_argument("Matrix dimensions must match for multiplication");
    }

    Matrix result(rows, other.cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            int sum = 0;

            for (int k = 0; k < cols; k++) {
                sum += get(i, k) * other.get(k, j);
            }

            result.set(i, j, sum);
        }
    }

    return result;
}

Matrix Matrix::transpose() const {
    Matrix transposedMatrix(cols, rows);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposedMatrix.set(j, i, get(i, j));
        }
    }

    return transposedMatrix;
}

void Matrix::print() const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::cout << get(i, j) << " ";
        }

        std::cout << '\n';
    }
}