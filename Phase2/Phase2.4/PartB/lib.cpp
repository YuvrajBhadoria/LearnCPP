#include <iostream>
#include "lib.hpp"

// ================= Client =================

Client::Client(int id, const std::string& name)
    : id(id), name(name)
{
    std::cout << "Client " << id << " created.\n";
}

int Client::getId() const {
    return id;
}

Client::~Client() {
    std::cout << "Client " << id << " destroyed.\n";
}

// ================= RequestHandler =================

RequestHandler::RequestHandler(
    const std::shared_ptr<Client>& client
) : client(client) {}

void RequestHandler::acceptRequest() {
    if (client) {
        std::cout << "Handling request for client "
                  << client->getId() << '\n';
    }
}

void RequestHandler::finishRequest() {
    std::cout << "Request handler finished.\n";
    client.reset();
}

// ================= BackgroundWorker =================

BackgroundWorker::BackgroundWorker(
    const std::shared_ptr<Client>& client
) : client(client) {}

void BackgroundWorker::processBackgroundWork() {
    if (client) {
        std::cout << "Processing background work for client "
                  << client->getId() << '\n';
    }
}

void BackgroundWorker::finishBackgroundWork() {
    std::cout << "Background worker finished.\n";
    client.reset();
}

// ================= Monitor =================

Monitor::Monitor(
    const std::shared_ptr<Client>& client
) : client(client) {}

void Monitor::monitorClient() {
    if (auto ptr = client.lock()) {
        std::cout << "Monitor: Client "
                  << ptr->getId()
                  << " is still alive.\n";
    } else {
        std::cout << "Monitor: Client session expired.\n";
    }
}
