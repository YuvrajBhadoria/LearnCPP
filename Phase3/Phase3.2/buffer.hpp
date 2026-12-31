#pragma once
#include <span>
#include <functional>

class Buffer {
    int size;
    float* data;

public:
    // Five rules of special member functions
    Buffer(const Buffer& other);
    Buffer& operator=(const Buffer& other);

    Buffer(Buffer&& other) noexcept;
    Buffer& operator=(Buffer&& other) noexcept;
    
    ~Buffer();
    
    //normal member functions
    Buffer(int size);
    void printBuffer() const;
    void scaleBuffer(float factor,int startIndex,int endIndex);
    void modifyBuffer(int index, float newValue);
    int getSize() const { return size; }

    float reduce(const std::function<float(float, float)>& operation, float initialValue);
    void apply(const std::function<float(float)>& operation);
    void applyRange(
        const std::function<float(float)>& operation,
        int startIndex,
        int endIndex
    );

};



