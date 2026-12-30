#include "engine.hpp"
#include <iostream>
#include <stdexcept>
#include <fstream>

void InMemoryStorage::SET(const std::string& key, const std::string& value) {
    storage[key] = value;
}

std::string InMemoryStorage::GET(const std::string& key) {
    auto it = storage.find(key);
    if (it != storage.end()) {
        return it->second;
    }
    return "";
}

void InMemoryStorage::DEL(const std::string& key) {
    storage.erase(key);
}


void FileBasedStorage::SET(const std::string& key,
    const std::string& value){
    
    std::ofstream file(filename,std::ios::app);
    
    if (!file) {
        throw std::runtime_error("Unable to open storage file");
    }

    file << key << " " << value << " " << "ACTIVE" << "\n";
    file.close();
}

std::string FileBasedStorage::GET(const std::string& input_key){    

    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error("Unable to open storage file");
    }

    std::string key;
    std::string value;
    std::string status;

    std::string latestValue = "";
    bool active = false;

    // Find the latest state of the requested key
    while (file >> key >> value >> status) {
        if (key == input_key) {
            latestValue = value;
            active = (status == "ACTIVE");
        }
    }

    if (file.bad()) {    
        throw std::runtime_error("Unable to read storage file");
    }

    file.close();

    if (!active) {
        return "";
    }

    return latestValue;
}

void FileBasedStorage::DEL(const std::string& input_key){
    std::string latestValue = FileBasedStorage::GET(input_key);

    if (latestValue.empty()) {
        std::cerr << "Key not found\n";
        return;
    }

    std::ofstream outfile(filename, std::ios::app);

    if (!outfile) {
        std::cerr << "Unable to open file for writing\n";
        return;
    }

    outfile << input_key << " "
            << latestValue << " DELETED\n";

    outfile.close();

    if (!outfile) {
        std::cerr << "Unable to save deletion\n";
        return;
    }
}