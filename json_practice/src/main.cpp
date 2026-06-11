#include <windows.h>
#include "JsonStorage.h"
#include "Repository.h"
#include "Menu.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);

    JsonStorage storage("data/employees.json");
    Repository  repo(storage);
    Menu        menu(repo);
    menu.run();

    return 0;
}
