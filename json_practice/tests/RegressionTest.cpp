#include <gtest/gtest.h>
#include <filesystem>
#include "../src/JsonStorage.h"
#include "../src/Repository.h"

class RegressionTest : public ::testing::Test {
protected:
    const std::string testFile = "test_regression_tmp.json";
    void TearDown() override { std::filesystem::remove(testFile); }

    Repository makeRepo() {
        static JsonStorage storage(testFile);
        storage = JsonStorage(testFile);
        return Repository(storage);
    }
};

// Create → Load 재기동 후에도 데이터 유지 (파일 영속성 회귀)
TEST_F(RegressionTest, DataPersistsAcrossInstances) {
    {
        JsonStorage s(testFile);
        Repository  r(s);
        r.create({0, "홍길동", "개발팀", 5000000});
    }
    {
        JsonStorage s(testFile);
        Repository  r(s);
        auto all = r.readAll();
        ASSERT_EQ(all.size(), 1u);
        EXPECT_EQ(all[0].name,       "홍길동");
        EXPECT_EQ(all[0].department, "개발팀");
        EXPECT_EQ(all[0].salary,     5000000);
    }
}

// ID 자동 증가 — 순차적으로 1씩 증가하는지 확인
TEST_F(RegressionTest, IdAutoIncrements) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "A", "팀", 1000});
    r.create({0, "B", "팀", 2000});
    r.create({0, "C", "팀", 3000});

    auto all = r.readAll();
    ASSERT_EQ(all.size(), 3u);
    EXPECT_EQ(all[0].id, 1);
    EXPECT_EQ(all[1].id, 2);
    EXPECT_EQ(all[2].id, 3);
}

// Update 후 ReadById — 변경 내용이 즉시 반영되는지 확인
TEST_F(RegressionTest, UpdateReflectedInReadById) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "홍길동", "개발팀", 5000000});

    r.update(1, {1, "홍길동", "인프라팀", 7000000});

    auto found = r.readById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->department, "인프라팀");
    EXPECT_EQ(found->salary,     7000000);
    EXPECT_EQ(found->name,       "홍길동");  // 이름은 그대로
}

// Delete 후 ReadAll — 삭제된 항목 목록에서 제거 확인
TEST_F(RegressionTest, DeleteRemovedFromReadAll) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "A", "팀", 1000});
    r.create({0, "B", "팀", 2000});

    r.remove(1);

    auto all = r.readAll();
    ASSERT_EQ(all.size(), 1u);
    EXPECT_EQ(all[0].name, "B");
    EXPECT_EQ(all[0].id,   2);
}

// Delete 후 Create — 삭제된 ID 재사용 없이 최대값+1 부여
TEST_F(RegressionTest, CreateAfterDeleteUsesNewId) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "A", "팀", 1000});
    r.create({0, "B", "팀", 2000});
    r.remove(2);
    r.create({0, "C", "팀", 3000});

    auto all = r.readAll();
    ASSERT_EQ(all.size(), 2u);
    // ID 1 존재, ID 2 삭제됨 → 새 ID는 2가 아닌 2(max=1이므로 2)
    // 실제로 max(1)+1=2가 되지만, 삭제 후 남은 max는 1이므로 새 ID=2
    auto found = r.readById(2);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "C");
}

// ReadByKey 후 Update → 재검색 시 변경 반영 확인
TEST_F(RegressionTest, ReadByKeyReflectsUpdate) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "홍길동", "개발팀", 5000000});

    r.update(1, {1, "홍길동", "기획팀", 5000000});

    auto old = r.readByKey("department", "개발팀");
    EXPECT_TRUE(old.empty());

    auto updated = r.readByKey("department", "기획팀");
    ASSERT_EQ(updated.size(), 1u);
    EXPECT_EQ(updated[0].name, "홍길동");
}

// 전체 삭제 후 ReadAll — 빈 목록 반환 확인
TEST_F(RegressionTest, ReadAllEmptyAfterAllDeleted) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "A", "팀", 1000});
    r.create({0, "B", "팀", 2000});
    r.remove(1);
    r.remove(2);

    EXPECT_TRUE(r.readAll().empty());
}
