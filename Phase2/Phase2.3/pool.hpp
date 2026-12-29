#pragma once
#include <cstddef>

class Client {
    int id;

public:
    Client(int id);
    ~Client();
};

class Pool {
    int maxClients = 0;
    int currentClients = 0;
    bool occupied[4]{};

    alignas(Client) std::byte clientBuffer[sizeof(Client) * 4];

public:
    Pool(int maxClients);
    ~Pool();

    Pool(const Pool&) = delete;
    Pool& operator=(const Pool&) = delete;

    Pool(Pool&&) = delete;
    Pool& operator=(Pool&&) = delete;

    Client* acquire(int id);
    void release(Client* client);
    void shutdown();
};

