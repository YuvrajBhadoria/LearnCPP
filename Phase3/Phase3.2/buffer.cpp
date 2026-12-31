#include "buffer.hpp"
#include <iostream>
#include <stdexcept>
#include <algorithm>  // std::copy, std::copy_n    // std::move
#include <new>        // std::bad_alloc

Buffer::Buffer(int bufferSize) : size(bufferSize) {
    if(bufferSize <= 0) {
        throw std::invalid_argument("Size must be positive.");
    }
    
    this->data = new float[bufferSize];

    for(int i = 0; i < bufferSize; ++i) {
        data[i] = (float)i * 1.0f + 1.0f; 
    }
    
}

Buffer::Buffer(const Buffer& other) : size(other.size) {
    try{
        std::cout << "Copy constructor called." << std::endl;
        data = new float[size];
        std::copy(other.data, other.data + size, data);
    }
    catch(const std::bad_alloc& e){
        std::cerr << "Memory allocation failed in copy constructor: " << e.what() << std::endl;
        throw;
    }
}

Buffer::Buffer(Buffer&& other) noexcept : size(other.size), data(other.data) {
    other.size = 0;
    other.data = nullptr;
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
        if(this != &other) {
            delete[] data;
            size = other.size;
            data = other.data;
            other.size = 0;
            other.data = nullptr;
        }

    return *this;
}

Buffer& Buffer::operator=(const Buffer& other) {
    
    if (this == &other) {
        return *this;
    }

    float* newData = new float[other.size];

    if (other.size > 0) {
        std::copy_n(other.data, other.size, newData);
    }

    delete[] data;

    data = newData;
    size = other.size;

    return *this;
}

void Buffer::printBuffer() const {
    std::cout << "[";
    for(int i = 0; i < size; ++i) {
        std::cout << data[i] << " , ";
    }
    std::cout << "]" << std::endl;
}

void Buffer::modifyBuffer(int index, float newValue) {
    
    if(index < 0 || index >= size) {
        throw std::out_of_range("Index is out of bounds.");
    }

    data[index] = newValue;

}

void Buffer::scaleBuffer(float factor,int startIndex,int endIndex) {
    if(startIndex < 0 || endIndex >= this->size || startIndex > endIndex) {
        throw std::out_of_range("Invalid start or end index.");
    }

    for(int i = startIndex; i <= endIndex; ++i) {
        this->data[i] *= factor;
    }
}

float Buffer::reduce(const std::function<float(float, float)>& operation, float initialValue) {
    float result = initialValue;
    for(int i = 0; i < size; ++i) {
        result = operation(result, data[i]);
    }
    return result;
}

void Buffer::apply(
    const std::function<float(float)>& operation
) {
    for (int i = 0; i < size; ++i) {
        data[i] = operation(data[i]);
    }
}

void Buffer::applyRange(
    const std::function<float(float)>& operation,
    int startIndex,
    int endIndex
) {
    if (startIndex < 0 ||
        endIndex >= size ||
        startIndex > endIndex) {
        throw std::out_of_range("Invalid range.");
    }

    std::span<float> view(
        data + startIndex,
        std::span<float>::size_type(endIndex - startIndex + 1)
    );

    for (float& value : view) {
        value = operation(value);
    }
}

Buffer::~Buffer() {
    delete[] data;
    data = nullptr;
    size = 0;
}

