#include <gtest/gtest.h>
#include <filesystem>
#include "../src/JsonStorage.h"
#include "../src/Repository.h"

class IntegrationTest : public ::testing::Test {
protected:
    const std::string testFile = "test_integration_tmp.json";
    void TearDown() override { std::filesystem::remove(testFile); }
};

// Create → ReadAll → ReadById → ReadByKey → Update → Delete 전체 흐름
TEST_F(IntegrationTest, FullCrudFlow) {
    JsonStorage storage(testFile);
    Repository  repo(storage);

    // Create
    repo.create({ 0, "홍길동", "개발팀", 5000000 });
    repo.create({ 0, "김철수", "기획팀", 4000000 });

    // ReadAll
    auto all = repo.readAll();
    ASSERT_EQ(all.size(), 2u);

    // ReadById — 존재하는 ID
    auto found = repo.readById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "홍길동");

    // ReadById — 없는 ID
    EXPECT_FALSE(repo.readById(99).has_value());

    // ReadByKey — 부서 검색 (string 필드)
    auto byDept = repo.readByKey("department", "기획팀");
    ASSERT_EQ(byDept.size(), 1u);
    EXPECT_EQ(byDept[0].name, "김철수");

    // ReadByKey — 급여 검색 (int 필드)
    auto bySalary = repo.readByKey("salary", "5000000");
    ASSERT_EQ(bySalary.size(), 1u);
    EXPECT_EQ(bySalary[0].name, "홍길동");

    // Update
    bool updated = repo.update(1, { 1, "홍길동", "인프라팀", 6000000 });
    ASSERT_TRUE(updated);
    EXPECT_EQ(repo.readById(1)->department, "인프라팀");
    EXPECT_EQ(repo.readById(1)->salary,     6000000);

    // Update — 없는 ID
    EXPECT_FALSE(repo.update(99, { 99, "없음", "없음", 0 }));

    // Delete
    bool removed = repo.remove(2);
    ASSERT_TRUE(removed);
    EXPECT_EQ(repo.readAll().size(), 1u);

    // Delete — 없는 ID
    EXPECT_FALSE(repo.remove(99));
}
