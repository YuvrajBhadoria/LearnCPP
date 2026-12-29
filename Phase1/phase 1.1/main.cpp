
// testing out random things keywords like 
// extern, inline, namespaces, default 
// parameters etc..
#include <iostream>
#include <climits>
#include "math.hpp"


inline int add(int a = 100, int b =200) {
    return a + b;
}


int main() {

    std::cout << add() << std::endl;
    std::cout << math::add(2,2) << std::endl;
    std::cout << count << std::endl;

}      
          