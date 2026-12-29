#pragma once
#include <string>
#include <memory>
class Client{
    int id;
    std::string name;
public:
    Client(int id, const std::string& name);
    int getId() const;
    ~Client();
};

class RequestHandler{
    std::shared_ptr<Client> client;
public:
    RequestHandler(const std::shared_ptr<Client>& client);
    void acceptRequest();
    void finishRequest();
};

class BackgroundWorker{
    std::shared_ptr<Client> client;
public:
    BackgroundWorker(const std::shared_ptr<Client>& client);
    void processBackgroundWork();
    void finishBackgroundWork();
};

class Monitor{
    std::weak_ptr<Client> client;
public:
    Monitor(const std::shared_ptr<Client>& client);
    void monitorClient();
};
    