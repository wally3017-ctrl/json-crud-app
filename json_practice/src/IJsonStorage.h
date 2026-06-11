#pragma once
#include "../include/nlohmann/json.hpp"

class IJsonStorage {
public:
    virtual ~IJsonStorage() = default;
    virtual nlohmann::json load() = 0;
    virtual void save(const nlohmann::json& data) = 0;
};
