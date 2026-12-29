#include <iostream>
#include "pool.hpp"

int main() {
    
    Pool pool(4);
    Client* client1 = pool.acquire(1); 
    pool.release(client1);
    Client* client2 = pool.acquire(1); 
    pool.release(client2);

    Client* client3 = pool.acquire(3);
    Client* client4 = pool.acquire(4);

    return 0; 
}

