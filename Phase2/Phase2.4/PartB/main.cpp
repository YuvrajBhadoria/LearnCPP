#include <iostream>
#include "lib.hpp"

int main() {
    int id;
    std::string name;

    std::cout << "Enter client ID: ";
    std::cin >> id;

    std::cout << "Enter client name: ";
    std::cin >> name;

    auto client = std::make_shared<Client>(id, name);

    RequestHandler handler(client);
    BackgroundWorker worker(client);
    Monitor monitor(client);

    client.reset();

    handler.acceptRequest();
    worker.processBackgroundWork();

    handler.finishRequest();

    monitor.monitorClient();

    worker.finishBackgroundWork();

    monitor.monitorClient();

    return 0;
}