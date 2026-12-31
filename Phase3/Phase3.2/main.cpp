#include <iostream>
#include <memory>
#include <utility>
#include "buffer.hpp"

int main() {

    Buffer A(5);
    
    std::cout << "Created buffer of size 5." << std::endl;
    std::cout << "A: ";
    A.printBuffer();
    std::cout << std::endl;

    Buffer B = A;
    std::cout << "Copied buffer A to buffer B." << std::endl;
    std::cout << std::endl;
    
    int index = 2;
    float newValue = 10.0f;
    A.modifyBuffer(index, newValue);
    std::cout << "Modifying A.....\n";
    std::cout << std::endl;

    std::cout << "A: ";
    A.printBuffer();
    std::cout << "B: ";
    B.printBuffer();
    std::cout << std::endl;

    Buffer C = std::move(A);
    std::cout << "Moving buffer A into C.\n" ;
    std::cout << std::endl;

    std::cout << "A: ";
    A.printBuffer();
    std::cout << "C: ";
    C.printBuffer();
    std::cout << std::endl;

    C.scaleBuffer( 2.0f, 1, 3);
    std::cout << "Scaling C by a factor of 2.\n";
    std::cout << "C: ";
    C.printBuffer();
    std::cout << std::endl;


    long double sum = C.reduce([](float x , float y) {
        return x + y;
    }, 0.0f);
    std::cout << "Sum of elements in C: " << sum << std::endl;


    float maxVal = C.reduce([](float x , float y) {
        return x > y ? x : y;
    }, std::numeric_limits<float>::lowest());
    std::cout << "Max value in C: " << maxVal << std::endl;

    float minVal = C.reduce([](float x , float y) {
        return x < y ? x : y;
    }, std::numeric_limits<float>::max());
    std::cout << "Min value in C: " << minVal << std::endl;

    float avgVal = C.reduce([](float x , float y) {
        return x + y;
    }, 0.0f) / static_cast<float>(C.getSize());
    std::cout << "Average value in C: " << avgVal << std::endl;
    
    // Square every element
    C.apply([](float x) {
        return x * x;
    });

    std::cout << "\nAfter squaring:\n";
    C.printBuffer();

    // Lambda with captured variable
    float subtract = 10.0f;

    C.apply([subtract](float x) {
        return x - subtract;
    });

    std::cout << "\nAfter subtracting 10:\n";
    C.printBuffer();

    // ReLU activation function
    C.apply([](float x) {
        return x > 0 ? x : 0.0f;
    });

    std::cout << "\nAfter applying ReLU:\n";
    C.printBuffer();

    // Scale only selected elements
    float factor = 2.0f;

    C.applyRange([factor](float x) {
        return x * factor;
    }, 2, 3);

    std::cout << "\nAfter scaling selected range:\n";
    C.printBuffer();

    return 0;
}



