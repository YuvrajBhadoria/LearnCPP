#include <iostream>
#include <memory>
#include <stdexcept>
#include <functional>
#include <unordered_map>
#include <sstream>
#include <cmath>

#include "engine.hpp"


std::string readInput(const std::string& prompt) {
    std::cout << prompt;

    std::string input;

    if (!std::getline(std::cin, input)) {
        throw std::runtime_error("Input closed");
    }

    return input;
}


Value parseValue(
    const std::string& type,
    const std::string& input
) {
    //could have used stoi() and stof() but isstringstream is more 
    //flexible when parsing multiple values

    std::istringstream stream(input);

    if (type == "INT") {
        int value;

        if (!(stream >> value)) {
            throw std::invalid_argument("Invalid integer");
        }

        stream >> std::ws;

        if (!stream.eof()) {
            throw std::invalid_argument("Invalid integer");
        }

        return value;
    }

    if (type == "FLOAT") {
        float value;

        if (!(stream >> value) || !std::isfinite(value)) {
            throw std::invalid_argument("Invalid float");
        }

        stream >> std::ws;

        if (!stream.eof()) {
            throw std::invalid_argument("Invalid float");
        }

        return value;
    }

    if (type == "STRING") {
        return input;
    }

    throw std::invalid_argument("Unsupported data type");
}


int main() {
    std::cout << "Storage Engine V2 Started\n";

    std::unique_ptr<Storage> storage;

    try {
        std::string choice = readInput(
            "Select backend (1: InMemory, 2: FileBased): "
        );

        if (choice == "1") {
            storage = std::make_unique<InMemoryStorage>();
        }
        else if (choice == "2") {
            storage = std::make_unique<FileBasedStorage>();
        }
        else {
            std::cerr << "Invalid choice\n";
            return 1;
        }
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    bool running = true;

    using Command = std::function<void()>;

    std::unordered_map<std::string, Command> commands = {

        {
            "SET", [&storage]() {
                std::string key = readInput("Enter key: ");

                std::string type = readInput(
                    "Enter type (INT/FLOAT/STRING): "
                );

                std::string input = readInput("Enter value: ");

                Value value = parseValue(type, input);

                storage->SET(key, value);

                std::cout << "OK\n";
            }
        },

        {
            "GET", [&storage]() {
                std::string key = readInput("Enter key: ");

                std::optional<Value> result = storage->GET(key);

                if (!result.has_value()) {
                    std::cout << "Key not found\n";
                    return;
                }

                std::cout << "Value: ";

                std::visit([](const auto& value) {
                    std::cout << value << '\n';
                }, *result);
            }
        },

        {
            "DEL", [&storage]() {
                std::string key = readInput("Enter key: ");

                storage->DEL(key);

                std::cout << "OK\n";
            }
        },

        {
            "EXIT", [&running]() {
                running = false;

                std::cout << "Exiting...\n";
            }
        }
    };

    while (running) {
        std::cout << "\nEnter command (SET/GET/DEL/EXIT): ";

        std::string command;

        if (!std::getline(std::cin, command)) {
            break;
        }

        auto it = commands.find(command);

        if (it == commands.end()) {
            std::cerr << "Invalid command\n";
            continue;
        }

        try {
            it->second();
        }
        catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';

            if (!std::cin) {
                break;
            }
        }
    }

    return 0;
}

