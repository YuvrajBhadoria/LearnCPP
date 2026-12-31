#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <optional>

using Value = std::variant<int, float, std::string>;

class Storage {
public:

   virtual void SET(const std::string& key, const Value& value) = 0;
   virtual std::optional<Value> GET(const std::string& key) = 0;
   virtual void DEL(const std::string& key) = 0;
   virtual ~Storage() = default;
 
};

class InMemoryStorage : public Storage {
private:
    std::unordered_map<std::string, Value> storage;

public:
      void SET(const std::string& key, const Value& value) override;
      std::optional<Value> GET(const std::string& key) override;
      void DEL(const std::string& key) override;
      ~InMemoryStorage() override = default;
};

class FileBasedStorage : public Storage {
private:
      std::string filename = "storage.txt";
public:
      void SET(const std::string& key, const Value& value) override;
      std::optional<Value> GET(const std::string& key) override;
      void DEL(const std::string& key) override;
      ~FileBasedStorage() override = default;
};


