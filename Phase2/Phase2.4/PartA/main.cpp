#include <iostream>
#include <limits>
#include <utility>
#include <exception>
#include "matrix.hpp"

int main() {
    int rows, cols;

    std::cout << "Enter rows and columns: ";
    std::cin >> rows >> cols;

    if (std::cin.fail()) {
        std::cerr << "Invalid input. Please enter integers.\n";
        return 1;
    }

    if (rows <= 0 || cols <= 0) {
        std::cerr << "Rows and columns must be positive integers.\n";
        return 1;
    }

    if (rows > std::numeric_limits<int>::max() / cols) {
        std::cerr << "Matrix size exceeds maximum allowed size.\n";
        return 1;
    }

    Matrix matrix(rows, cols);

    matrix.read();

    std::cout << "Original Matrix:\n";
    matrix.print();

    std::cout << "Sum: " << matrix.sum() << '\n';

    Matrix transposedMatrix = matrix.transpose();

    std::cout << "Transposed Matrix:\n";
    transposedMatrix.print();

    auto newMatrix = transposedMatrix;

    auto newMatrix2 = newMatrix.transpose();
    
    newMatrix2.print();


    return 0;
}