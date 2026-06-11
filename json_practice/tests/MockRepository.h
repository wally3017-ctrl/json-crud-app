#pragma once
#include <gmock/gmock.h>
#include "../src/Repository.h"
#include "MockJsonStorage.h"

class MockRepository : public Repository {
public:
    explicit MockRepository(IJsonStorage& storage) : Repository(storage) {}

    MOCK_METHOD(void,                    create,     (const Employee& emp),                                        (override));
    MOCK_METHOD(std::vector<Employee>,   readAll,    (),                                                           (override));
    MOCK_METHOD(std::optional<Employee>, readById,   (int id),                                                     (override));
    MOCK_METHOD(std::vector<Employee>,   readByKey,  (const std::string& field, const std::string& value),        (override));
    MOCK_METHOD(bool,                    update,     (int id, const Employee& emp),                                (override));
    MOCK_METHOD(bool,                    remove,     (int id),                                                     (override));
};
