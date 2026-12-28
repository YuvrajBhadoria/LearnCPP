#pragma once

struct Matrix {
private:
    int rows = 0;
    int cols = 0;
    int* data = nullptr;
    
    public:

        // Default constructor
    Matrix() = default;

    // Move constructor
    Matrix(Matrix&& other) noexcept;

    // Prevent shallow copying
    Matrix(const Matrix& other) = delete;
    Matrix& operator=(const Matrix& other) = delete;
    
    void init(int rows, int cols);
    void read();
    void print() const;
    int get(int row, int col) const;
    void set(int row, int col, int value);
    long long sum() const;
    Matrix transpose() const;
    void shutdown();
};