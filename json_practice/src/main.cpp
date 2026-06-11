#include <iostream>
#include <windows.h>
#include "JsonStorage.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::cout << "JSON CRUD 콘솔 애플리케이션 - Phase 1 빌드 확인\n";

    JsonStorage storage("data/employees.json");
    auto data = storage.load();
    std::cout << "데이터 로드 성공: " << data.dump(4) << "\n";

    return 0;
}
