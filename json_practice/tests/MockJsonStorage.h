#pragma once
#include <gmock/gmock.h>
#include "../src/IJsonStorage.h"

class MockJsonStorage : public IJsonStorage {
public:
    MOCK_METHOD(nlohmann::json, load, (), (override));
    MOCK_METHOD(void, save, (const nlohmann::json&), (override));
};
