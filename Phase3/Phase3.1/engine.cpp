#include "engine.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <cmath>

void InMemoryStorage::SET(const std::string& key, const Value& value) {
    storage[key] = value;
}

std::optional<Value> InMemoryStorage::GET(const std::string& key) {
    auto it = storage.find(key);
    if (it != storage.end()) {
        return it->second;
    }
    return std::nullopt;
}

void InMemoryStorage::DEL(const std::string& key) {
    storage.erase(key);
}


void FileBasedStorage::SET(
    const std::string& key,
    const Value& value
) {
    // Prepare the record before writing it.
    std::ostringstream record;

    record << "SET " << std::quoted(key) << " ";

    std::visit([&record](const auto& val) {
        using T = std::decay_t<decltype(val)>;

        if constexpr (std::is_same_v<T, int>) {
            record << "INT " << val;
        }

        else if constexpr (std::is_same_v<T, float>) {
            if (!std::isfinite(val)) {
                throw std::invalid_argument(
                    "Float must be finite"
                );
            }

            record << "FLOAT "
                   << std::setprecision(
                       std::numeric_limits<float>::max_digits10
                   )
                   << val;
        }

        else if constexpr (std::is_same_v<T, std::string>) {
            if (val.find_first_of("\r\n") != std::string::npos) {
                throw std::invalid_argument(
                    "Multiline values are not supported"
                );
            }

            record << "STRING " << std::quoted(val);
        }

    }, value);

    if (key.find_first_of("\r\n") != std::string::npos) {
        throw std::invalid_argument("Invalid key");
    }

    std::ofstream file(filename, std::ios::app);

    if (!file) {
        throw std::runtime_error(
            "Unable to open storage file"
        );
    }

    file << record.str() << '\n';
    file.close();

    if (!file) {
        throw std::runtime_error(
            "Unable to save value"
        );
    }
}


std::optional<Value> FileBasedStorage::GET(
    const std::string& input_key
) {
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error(
            "Unable to open storage file"
        );
    }

    std::optional<Value> latestValue;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream record(line);

        std::string operation;
        std::string key;

        if (!(record >> operation >> std::quoted(key))) {
            throw std::runtime_error("Invalid storage record");
        }

        if (key != input_key) {
            continue;
        }

        if (operation == "DEL") {
            latestValue.reset();
            continue;
        }

        if (operation != "SET") {
            throw std::runtime_error(
                "Unknown storage operation"
            );
        }

        std::string type;
        record >> type;

        if (type == "INT") {
            int value;

            if (!(record >> value)) {
                throw std::runtime_error("Invalid integer");
            }

            latestValue = value;
        }

        else if (type == "FLOAT") {
            float value;

            if (!(record >> value) || !std::isfinite(value)) {
                throw std::runtime_error("Invalid float");
            }

            latestValue = value;
        }

        else if (type == "STRING") {
            std::string value;

            if (!(record >> std::quoted(value))) {
                throw std::runtime_error("Invalid string");
            }

            latestValue = value;
        }

        else {
            throw std::runtime_error(
                "Unknown stored data type"
            );
        }

        record >> std::ws;

        if (!record.eof()) {
            throw std::runtime_error("Invalid storage record");
        }
    }

    if (file.bad()) {
        throw std::runtime_error(
            "Unable to read storage file"
        );
    }

    return latestValue;
}


void FileBasedStorage::DEL(const std::string& key) {

    if (!GET(key).has_value()) {
        return;
    }

    std::ofstream file(filename, std::ios::app);

    if (!file) {
        throw std::runtime_error(
            "Unable to open storage file"
        );
    }

    file << "DEL " << std::quoted(key) << '\n';

    file.close();

    if (!file) {
        throw std::runtime_error(
            "Unable to save deletion"
        );
    }
}