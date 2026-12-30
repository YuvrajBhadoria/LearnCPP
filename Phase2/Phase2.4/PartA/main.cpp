#include <iostream>
#include <limits>
#include <utility>
#include <exception>
#include "matrix.hpp"

int main() {
    int row1, col1;

    std::cout << "Enter rows and columns: ";
    std::cin >> row1 >> col1;

    if (std::cin.fail()) {
        std::cerr << "Invalid input. Please enter integers.\n";
        return 1;
    }

    if (row1 <= 0 || col1 <= 0) {
        std::cerr << "Rows and columns must be positive integers.\n";
        return 1;
    }

    if (row1 > std::numeric_limits<int>::max() / col1) {
        std::cerr << "Matrix size exceeds maximum allowed size.\n";
        return 1;
    }

    Matrix matrix(row1, col1);
    matrix.read();

    std::cout << "Matrix A:\n";
    matrix.print();

    int row2, col2;
    std::cout << "Enter rows and columns for second matrix: ";
    std::cin >> row2 >> col2;

    if (std::cin.fail()) {
        std::cerr << "Invalid input. Please enter integers.\n";
        return 1;
    }

    if (row2 <= 0 || col2 <= 0) {
        std::cerr << "Rows and columns must be positive integers.\n";
        return 1;
    }

    if (row2 > std::numeric_limits<int>::max() / col2) {
        std::cerr << "Matrix size exceeds maximum allowed size.\n";
        return 1;
    }

    Matrix matrix2(row2, col2);
    matrix2.read();

    std::cout << "Matrix B:\n";
    matrix2.print();

    try {
        Matrix sumMatrix = matrix + matrix2;
        std::cout << "Sum of A and B:\n";
        sumMatrix.print();
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error adding matrices: " << e.what() << '\n';
    }

    try {
        Matrix diffMatrix = matrix - matrix2;
        std::cout << "Difference of A and B:\n";
        diffMatrix.print();
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error subtracting matrices: " << e.what() << '\n';
    }

    try {
        Matrix productMatrix = matrix * matrix2;
        std::cout << "Product of A and B:\n";
        productMatrix.print();
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error multiplying matrices: " << e.what() << '\n';
    }

    try {
        Matrix transposedMatrix = matrix.transpose();
        std::cout << "Transposed Matrix A:\n";
        transposedMatrix.print();
    } catch (const std::exception& e) {
        std::cerr << "Error transposing matrix: " << e.what() << '\n';
    }

    try {
        Matrix transposedMatrix2 = matrix2.transpose();
        std::cout << "Transposed Matrix B:\n";
        transposedMatrix2.print();
    } catch (const std::exception& e) {
        std::cerr << "Error transposing matrix: " << e.what() << '\n';
    }


    return 0;
}