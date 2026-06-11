#pragma once
#include "IJsonStorage.h"
#include "Employee.h"
#include <vector>
#include <optional>
#include <string>

class Repository {
public:
    explicit Repository(IJsonStorage& storage);
    virtual ~Repository() = default;

    virtual void                     create(const Employee& emp);
    virtual std::vector<Employee>    readAll();
    virtual std::optional<Employee>  readById(int id);
    virtual std::vector<Employee>    readByKey(const std::string& field, const std::string& value);
    virtual bool                     update(int id, const Employee& emp);
    virtual bool                     remove(int id);

private:
    IJsonStorage& storage_;
    int           nextId();

    static Employee        fromJson(const nlohmann::json& j);
    static nlohmann::json  toJson(const Employee& e);
};
