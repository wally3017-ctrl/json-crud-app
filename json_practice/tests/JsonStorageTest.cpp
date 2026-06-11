#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>
#include "../src/JsonStorage.h"

class JsonStorageTest : public ::testing::Test {
protected:
    const std::string testFile = "test_employees_tmp.json";

    void TearDown() override {
        std::filesystem::remove(testFile);
    }
};

// 파일이 없을 때 빈 구조 반환
TEST_F(JsonStorageTest, LoadReturnsEmptyWhenFileNotExists) {
    JsonStorage storage("nonexistent_file_xyz.json");
    auto j = storage.load();

    EXPECT_TRUE(j.contains("employees"));
    EXPECT_TRUE(j["employees"].empty());
}

// 저장 후 로드 시 동일 데이터 반환 (round-trip)
TEST_F(JsonStorageTest, SaveAndLoadRoundTrip) {
    JsonStorage storage(testFile);
    nlohmann::json data = {
        {"employees", {{
            {"id", 1}, {"name", "홍길동"},
            {"department", "개발팀"}, {"salary", 5000000}
        }}}
    };
    storage.save(data);

    auto loaded = storage.load();
    EXPECT_EQ(loaded["employees"][0]["name"], "홍길동");
    EXPECT_EQ(loaded["employees"][0]["id"], 1);
    EXPECT_EQ(loaded["employees"][0]["salary"], 5000000);
}

// 저장된 파일이 4칸 들여쓰기 형식(pretty print)인지 확인
TEST_F(JsonStorageTest, SaveWritesPrettyJson) {
    JsonStorage storage(testFile);
    nlohmann::json data = { {"employees", nlohmann::json::array()} };
    storage.save(data);

    std::ifstream f(testFile);
    std::string content((std::istreambuf_iterator<char>(f)), {});
    EXPECT_NE(content.find("    "), std::string::npos);
}
