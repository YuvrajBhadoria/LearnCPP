#include <iostream>
#include "matrix.hpp"
#include <limits>   

int main() {
    int rows, cols;

    std::cout << "Enter rows and columns: ";
    std::cin >> rows >> cols;
    if(std::cin.fail()) {
        std::cerr << "Invalid input. Please enter integers." << std::endl;
        return 1;
    }

    if(rows <= 0 || cols <= 0) {
        std::cerr << "Rows and columns must be positive integers." << std::endl;
        return 1;
    }

    if(rows > __INT32_MAX__/cols){
        std::cerr << "Matrix size exceeds maximum allowed size." << std::endl;
        return 1;
    }

    Matrix matrix;

    matrix.init(rows, cols);
    matrix.read();

    std::cout << "Original Matrix:\n";
    matrix.print();

    std::cout << "Sum: " << matrix.sum() << '\n';


    Matrix transposedMatrix = matrix.transpose();
    std::cout << "Transposed Matrix:\n";
    transposedMatrix.print();


    matrix.shutdown();
    transposedMatrix.shutdown();

    return 0;
}