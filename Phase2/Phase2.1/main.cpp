#include <iostream>
#include <span>

int global = 10;
int globalZero;

void process() {
    static int count = 1;
    int local = 20;
    int* ptr = new int(30);
    int L = 10;

    // Print addresses here
    std::cout << "Address of global: " << &global << std::endl;
    std::cout << "Address of globalZero: " << &globalZero << std::endl;
    std::cout << "Address of count: " << &count << std::endl;
    std::cout << "Address of local: " << &local << std::endl;
    std::cout << "Address of ptr: " << ptr << std::endl;
    std::cout << "Address of L: " << &L << std::endl;

    delete ptr;
}

void sizeOfArray(std::span<int> arr) {
    std::cout << "Inside sizeOfArray function:" << std::endl;
    std::cout << "Size of arr: " << sizeof(arr) << std::endl;
}


int main(){

    int arr[5] = {1, 2, 3, 4, 5};

    std::cout << "sizeof(arr): " << sizeof(arr) << std::endl;

    sizeOfArray(arr);

    // process();
    // int mainLocal = 40;
    // std::cout << "Address of mainLocal: " << &mainLocal << std::endl;
    return 0;
}