#include <iostream>
#include "engine.hpp"
#include <memory>
#include <stdexcept>

int main() {
    std::cout << "Storage Engine Started" << std::endl;
    std::cout << "Select backend storage engine (1 for InMemory, 2 for FileBased): ";
    
    int choice{};

    if (!(std::cin >> choice)) {
        std::cerr << "Invalid input.\n";
        return 1;
    }

    if (choice != 1 && choice != 2) {
        std::cerr << "Invalid choice. Exiting." << std::endl;
        return 1;
    } 

    std::unique_ptr<Storage> storage = nullptr;

    if (choice == 1) {
        storage = std::make_unique<InMemoryStorage>();
    } else {
        storage = std::make_unique<FileBasedStorage>();
    }

    while (true) {
        std::cout << "Enter command (SET/GET/DEL/EXIT): ";
        std::string command;
        std::cin >> command;

        if (command == "SET") {
            std::cout << "Enter key: ";
            std::string key;
            std::cin >> key;
            std::cout << "Enter value: ";
            std::string value;
            std::cin >> value;
            try{
                storage->SET(key, value);
                std::cout << "OK" << std::endl;   
            }
            catch(const std::exception& e){
                std::cerr << "Error: " << e.what() << std::endl;
            }
        } else if (command == "GET") {
            std::cout << "Enter key: ";
            std::string key;
            std::cin >> key;
            try{
                std::string value = storage->GET(key);
                if (value.empty()) {
                    std::cout << "Key not found." << std::endl;
                } else {
                    std::cout << "Value: " << value << std::endl;
                }
            }
            catch(const std::exception& e){
                std::cerr << "Error: " << e.what() << std::endl;
            }
        } else if (command == "DEL") {
            std::cout << "Enter key: ";
            std::string key;
            std::cin >> key;
            try{
                storage->DEL(key);
                std::cout << "OK" << std::endl;
            }
            catch(const std::exception& e){
                std::cerr << "Error: " << e.what() << std::endl;
            }
        } else if (command == "EXIT") {
            std::cout << "Exiting..." << std::endl;
            break;
        } else {
            std::cerr << "Invalid command." << std::endl;
        }
    }

    return 0;
}


