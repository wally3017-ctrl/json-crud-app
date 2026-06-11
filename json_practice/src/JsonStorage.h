#pragma once
#include "IJsonStorage.h"
#include <string>

class JsonStorage : public IJsonStorage {
public:
    explicit JsonStorage(const std::string& filePath);
    nlohmann::json load() override;
    void save(const nlohmann::json& data) override;
private:
    std::string filePath_;
};
