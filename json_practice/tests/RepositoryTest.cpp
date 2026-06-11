#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "MockJsonStorage.h"
#include "../src/Repository.h"

using ::testing::Return;
using ::testing::_;

class RepositoryTest : public ::testing::Test {
protected:
    MockJsonStorage mockStorage;

    nlohmann::json emptyDb() {
        return { {"employees", nlohmann::json::array()} };
    }
    nlohmann::json oneRecordDb() {
        return { {"employees", {{
            {"id", 1}, {"name", "홍길동"},
            {"department", "개발팀"}, {"salary", 5000000}
        }}} };
    }
    nlohmann::json twoRecordDb() {
        return { {"employees", {
            {{"id", 1}, {"name", "홍길동"},   {"department", "개발팀"}, {"salary", 5000000}},
            {{"id", 2}, {"name", "김철수"},   {"department", "기획팀"}, {"salary", 4000000}}
        }} };
    }
};

// create — 빈 DB에 레코드 추가 후 save 호출 확인
TEST_F(RepositoryTest, CreateSavesNewEmployee) {
    EXPECT_CALL(mockStorage, load())
        .WillOnce(Return(emptyDb()))   // nextId() 호출용
        .WillOnce(Return(emptyDb()));  // create() 내부 load()
    EXPECT_CALL(mockStorage, save(_)).Times(1);

    Repository repo(mockStorage);
    repo.create({ 0, "김영희", "마케팅팀", 3500000 });
}

// readAll — 전체 레코드 반환
TEST_F(RepositoryTest, ReadAllReturnsAllEmployees) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(twoRecordDb()));

    Repository repo(mockStorage);
    auto result = repo.readAll();
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0].name, "홍길동");
    EXPECT_EQ(result[1].name, "김철수");
}

// readById — 존재하는 ID 조회
TEST_F(RepositoryTest, ReadByIdReturnsEmployeeWhenExists) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(oneRecordDb()));

    Repository repo(mockStorage);
    auto result = repo.readById(1);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->name,       "홍길동");
    EXPECT_EQ(result->department, "개발팀");
    EXPECT_EQ(result->salary,     5000000);
}

// readById — 없는 ID 조회 시 nullopt 반환
TEST_F(RepositoryTest, ReadByIdReturnsNulloptWhenNotExists) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(emptyDb()));

    Repository repo(mockStorage);
    auto result = repo.readById(99);
    EXPECT_FALSE(result.has_value());
}

// readByKey — 부서명으로 검색
TEST_F(RepositoryTest, ReadByKeyFiltersCorrectly) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(twoRecordDb()));

    Repository repo(mockStorage);
    auto result = repo.readByKey("department", "기획팀");
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0].name, "김철수");
}

// update — 존재하는 ID 수정 후 save 호출 확인
TEST_F(RepositoryTest, UpdateReturnsTrueAndSavesWhenExists) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(oneRecordDb()));
    EXPECT_CALL(mockStorage, save(_)).Times(1);

    Repository repo(mockStorage);
    bool ok = repo.update(1, { 1, "홍길동", "인프라팀", 6000000 });
    EXPECT_TRUE(ok);
}

// update — 없는 ID 수정 시 false 반환, save 미호출
TEST_F(RepositoryTest, UpdateReturnsFalseWhenNotExists) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(emptyDb()));
    EXPECT_CALL(mockStorage, save(_)).Times(0);

    Repository repo(mockStorage);
    bool ok = repo.update(99, { 99, "없음", "없음", 0 });
    EXPECT_FALSE(ok);
}

// remove — 존재하는 ID 삭제 후 save 호출 확인
TEST_F(RepositoryTest, RemoveReturnsTrueAndSavesWhenExists) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(oneRecordDb()));
    EXPECT_CALL(mockStorage, save(_)).Times(1);

    Repository repo(mockStorage);
    bool ok = repo.remove(1);
    EXPECT_TRUE(ok);
}

// remove — 없는 ID 삭제 시 false 반환, save 미호출
TEST_F(RepositoryTest, RemoveReturnsFalseWhenNotExists) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(emptyDb()));
    EXPECT_CALL(mockStorage, save(_)).Times(0);

    Repository repo(mockStorage);
    bool ok = repo.remove(99);
    EXPECT_FALSE(ok);
}
