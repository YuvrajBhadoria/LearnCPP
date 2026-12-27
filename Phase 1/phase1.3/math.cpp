#include <iostream>
#include "math.hpp"

int ADD(int a, int b) {
    return a + b;
}

int SUB(int a, int b) {
    return a - b;
}

int MUL(int a, int b) {
    return a * b;
}

int DIV(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("Division by zero is not allowed.");
    }
    return a / b;
}

int AND(int a, int b) {
    return a & b;
}

int OR(int a, int b) {
    return a | b;
}

int XOR(int a, int b) {
    return a ^ b;
}

void EXIT() {
    std::cout << "Exiting the program." << std::endl;
    std::exit(0);
}

int calculate(Operation op, int a, int b) {
    return op(a, b);
}

std::unordered_map<std::string, Operation> operations = {
    {"ADD", ADD},
    {"SUB", SUB},
    {"MUL", MUL},
    {"DIV", DIV},
    {"AND", AND},
    {"OR", OR},
    {"XOR", XOR}
};



