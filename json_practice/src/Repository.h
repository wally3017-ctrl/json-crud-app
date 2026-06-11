#pragma once
#include "IJsonStorage.h"
#include "Employee.h"
#include <vector>
#include <optional>
#include <string>

class Repository {
public:
    explicit Repository(IJsonStorage& storage);

    void                     create(const Employee& emp);
    std::vector<Employee>    readAll();
    std::optional<Employee>  readById(int id);
    std::vector<Employee>    readByKey(const std::string& field, const std::string& value);
    bool                     update(int id, const Employee& emp);
    bool                     remove(int id);

private:
    IJsonStorage& storage_;
    int           nextId();

    static Employee        fromJson(const nlohmann::json& j);
    static nlohmann::json  toJson(const Employee& e);
};
