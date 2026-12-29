#include <iostream>
#include "pool.hpp"

Client::Client(int id) : id(id) {
    if(id < 0) {
        std::cerr << "Invalid client ID: " << id << ". ID must be non-negative." << std::endl;
        throw std::invalid_argument("Client ID must be non-negative.");
    }
    this->id = id;
    std::cout << "Client " << id << " created." << std::endl;
}

Client::~Client() {
    std::cout << "Client " << id << " destroyed." << std::endl;
}

Pool::Pool(int maxClients) : maxClients(maxClients) {
    if(maxClients <= 0 || maxClients > 4) {
        std::cerr << "Invalid maxClients value: " << maxClients << ". It must be greater than zero and less than or equal to 4." << std::endl;
        throw std::invalid_argument("maxClients must be greater than zero and less than or equal to 4.");
    }
    std::cout << "Pool created with max clients: " << maxClients << std::endl;
}

Pool::~Pool() {
    shutdown();
}

Client* Pool::acquire(int id) {
    if (currentClients >= maxClients) {
        std::cout << "Cannot acquire client " << id << ": pool is full." << std::endl;
        return nullptr;
    }

    if(id < 0) {
        std::cerr << "Invalid client ID: " << id << ". ID must be non-negative." << std::endl;
        return nullptr;
    }

    int slotIndex = -1;
    for (int i = 0; i < maxClients; ++i) {
        if (!occupied[i]) {
            slotIndex = i;
            break;
        }
    }
    if(slotIndex == -1) {
        std::cerr << "No available slots for client " << id << "." << std::endl;
        return nullptr;
    }
    
    Client* client = new (clientBuffer + slotIndex * sizeof(Client)) Client(id);
    
    occupied[slotIndex] = true;
    currentClients++;
    
    std::cout << "Client " << id << " acquired. Current clients: " << currentClients << std::endl;
    
    return client;
}

void Pool::shutdown() {
    std::cout << "Pool is shutting down." << std::endl;
    for (int i = 0; i < maxClients; i++) {
        Client* client = reinterpret_cast<Client*>(clientBuffer + i * sizeof(Client));
        if (occupied[i]) {
            client->~Client();
            occupied[i] = false;
            client = nullptr;
            std::cout << "Client in slot " << i << " released during shutdown." << std::endl;
        }
    }
    currentClients = 0;
    std::cout << "Pool shutdown complete." << std::endl;
    
}

void Pool::release(Client* client) {
    if (client == nullptr) {
        std::cerr << "Cannot release a null client." << std::endl;
        return;
    }

    int slotIndex = -1;
    for (int i = 0; i < maxClients; i++) {
        if (occupied[i]) {
            Client* currentClient = reinterpret_cast<Client*>(clientBuffer + i * sizeof(Client));
            if (currentClient == client) {
                slotIndex = i;
                break;
            }
        }
    }

    if (slotIndex < 0 || slotIndex >= maxClients || !occupied[slotIndex]) {
        std::cerr << "Invalid client release attempt." << std::endl;
        return;
    }

    occupied[slotIndex] = false;

    client->~Client();
    client = nullptr;
    currentClients--;
    
    std::cout << "Client released. Current clients: " << currentClients << std::endl;
}