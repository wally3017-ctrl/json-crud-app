#include "JsonStorage.h"
#include <fstream>
#include <stdexcept>

JsonStorage::JsonStorage(const std::string& filePath)
    : filePath_(filePath) {}

// POC demo_parse_from_file() 패턴 적용
nlohmann::json JsonStorage::load() {
    std::ifstream file(filePath_);
    if (!file.is_open()) {
        return { {"employees", nlohmann::json::array()} };
    }
    try {
        nlohmann::json j;
        file >> j;
        return j;
    }
    catch (const nlohmann::json::exception&) {
        return { {"employees", nlohmann::json::array()} };
    }
}

// POC demo_build_and_serialize() 패턴 적용 — .dump(4) 4칸 들여쓰기
void JsonStorage::save(const nlohmann::json& data) {
    std::ofstream file(filePath_);
    if (!file.is_open()) {
        throw std::ios_base::failure("파일을 열 수 없습니다: " + filePath_);
    }
    file << data.dump(4);
}
