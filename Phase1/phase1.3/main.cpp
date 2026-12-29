#include <iostream>
#include "math.hpp"



int main() {

    struct Client {
        char authenticated;
        char connected;
        int fd;
    };

    std::cout << "Size of Client struct: " << sizeof(Client) << " bytes" << std::endl;
    std::cout << "Align of connected: " << alignof(Client) << " bytes" << std::endl;

    while(true){
        std::cout << "Enter operation (ADD, SUB, MUL, DIV, AND, OR, XOR) or EXIT to quit: ";
        std::string op;
        std::cin >> op;

        if(op == "EXIT") {
            EXIT();
        }

        int a, b;
        std::cout << "Enter two integers: ";
        std::cin >> a >> b;
        if(std::cin.fail()) {
            std::cout << "Invalid input. Please enter integers." << std::endl;
            std::cin.clear(); // clear the error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            continue;
        }

        try {
            auto it = operations.find(op);
            if(it != operations.end()) {
                Operation operation = it->second;
                int result = calculate(operation, a, b);
                std::cout << "Result: " << result << std::endl;
            } else {
                throw std::out_of_range("Invalid operation.");
            }
        } catch(const std::out_of_range&) {
            std::cout << "Invalid operation." << std::endl;
        } catch(const std::invalid_argument& e) {
            std::cout << e.what() << std::endl;
        }


    }
    
    return 0;
}