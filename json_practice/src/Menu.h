#pragma once
#include "Repository.h"
#include <iostream>

class Menu {
public:
    explicit Menu(Repository& repo,
                  std::istream& in  = std::cin,
                  std::ostream& out = std::cout);
    void run();

private:
    void showList();
    void searchRecord();
    void addRecord();
    void editRecord();
    void deleteRecord();
    void printEmployee(const Employee& e);

    Repository&   repo_;
    std::istream& in_;
    std::ostream& out_;
};
