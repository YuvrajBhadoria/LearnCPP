#pragma once
#include <vector>

struct Matrix {
private:
    int rows = 0;
    int cols = 0;
    std::vector<int> data;

public:

    
    Matrix(const Matrix&) = default;
    Matrix& operator=(const Matrix&) = default;

    Matrix(Matrix&& other) noexcept;
    Matrix& operator=(Matrix&& other) noexcept;

    Matrix(int rows, int cols);

    
    void read();
    void print() const;
    int get(int row, int col) const;
    void set(int row, int col, int value);
    long long sum() const;
    Matrix transpose() const;
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
};