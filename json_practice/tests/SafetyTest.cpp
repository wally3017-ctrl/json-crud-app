#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <sstream>
#include <filesystem>
#include "../src/JsonStorage.h"
#include "../src/Repository.h"
#include "../src/Menu.h"

class SafetyTest : public ::testing::Test {
protected:
    const std::string testFile = "test_safety_tmp.json";
    void TearDown() override { std::filesystem::remove(testFile); }
};

// 존재하지 않는 ID 삭제 — false 반환, 크래시 없음
TEST_F(SafetyTest, RemoveNonexistentIdReturnsFalse) {
    JsonStorage s(testFile);
    Repository  r(s);
    EXPECT_FALSE(r.remove(999));
}

// 존재하지 않는 ID 수정 — false 반환, 크래시 없음
TEST_F(SafetyTest, UpdateNonexistentIdReturnsFalse) {
    JsonStorage s(testFile);
    Repository  r(s);
    EXPECT_FALSE(r.update(999, {999, "없음", "없음", 0}));
}

// 동일 ID 중복 삭제 — 두 번째 호출은 false 반환
TEST_F(SafetyTest, DoubleDeletionReturnsFalseOnSecond) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "홍길동", "개발팀", 5000000});

    EXPECT_TRUE(r.remove(1));
    EXPECT_FALSE(r.remove(1));
}

// 빈 DB에서 ReadById — nullopt 반환, 크래시 없음
TEST_F(SafetyTest, ReadByIdOnEmptyDbReturnsNullopt) {
    JsonStorage s(testFile);
    Repository  r(s);
    EXPECT_FALSE(r.readById(1).has_value());
}

// 빈 이름/부서 — 저장 후 동일 값으로 복원
TEST_F(SafetyTest, EmptyStringFieldsSavedAndLoaded) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "", "", 0});

    auto found = r.readById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name,       "");
    EXPECT_EQ(found->department, "");
    EXPECT_EQ(found->salary,     0);
}

// 음수 급여 — 저장 후 동일 값으로 복원 (도메인 검증은 UI 책임)
TEST_F(SafetyTest, NegativeSalarySavedAndLoaded) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "테스터", "QA팀", -1});

    auto found = r.readById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->salary, -1);
}

// 한국어 + 특수문자 이름 — 저장·로드 무결성 확인
TEST_F(SafetyTest, SpecialCharacterNamesRoundTrip) {
    JsonStorage s(testFile);
    Repository  r(s);
    r.create({0, "홍길동 (Hong)", "R&D / 연구팀", 5000000});

    auto found = r.readById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name,       "홍길동 (Hong)");
    EXPECT_EQ(found->department, "R&D / 연구팀");
}

// 매우 긴 문자열 — 저장·로드 크래시 없음
TEST_F(SafetyTest, VeryLongStringDoesNotCrash) {
    JsonStorage s(testFile);
    Repository  r(s);
    std::string longName(500, 'A');
    EXPECT_NO_THROW(r.create({0, longName, "팀", 1000}));

    auto found = r.readById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name.size(), 500u);
}

// 잘못된 메뉴 입력 — 크래시 없이 안내 메시지 출력
TEST_F(SafetyTest, InvalidMenuInputDoesNotCrash) {
    JsonStorage s(testFile);
    Repository  r(s);

    std::istringstream in("9\n99\nabc\n0\n");
    std::ostringstream out;
    Menu menu(r, in, out);

    EXPECT_NO_THROW(menu.run());
    EXPECT_NE(out.str().find("올바른 메뉴를 선택해 주세요"), std::string::npos);
}

// 빈 DB에서 전체 목록 조회 — "등록된 직원이 없습니다" 출력, 크래시 없음
TEST_F(SafetyTest, ShowListOnEmptyDbPrintsEmptyMessage) {
    JsonStorage s(testFile);
    Repository  r(s);

    std::istringstream in("1\n0\n");
    std::ostringstream out;
    Menu menu(r, in, out);
    EXPECT_NO_THROW(menu.run());

    EXPECT_NE(out.str().find("등록된 직원이 없습니다"), std::string::npos);
}

// 존재하지 않는 ID 수정 시도 — 크래시 없이 안내 메시지 출력
TEST_F(SafetyTest, EditNonexistentIdPrintsNotFound) {
    JsonStorage s(testFile);
    Repository  r(s);

    std::istringstream in("4\n999\n0\n");
    std::ostringstream out;
    Menu menu(r, in, out);
    EXPECT_NO_THROW(menu.run());

    EXPECT_NE(out.str().find("찾을 수 없습니다"), std::string::npos);
}

// 존재하지 않는 ID 삭제 시도 — 크래시 없이 안내 메시지 출력
TEST_F(SafetyTest, DeleteNonexistentIdPrintsNotFound) {
    JsonStorage s(testFile);
    Repository  r(s);

    std::istringstream in("5\n999\n0\n");
    std::ostringstream out;
    Menu menu(r, in, out);
    EXPECT_NO_THROW(menu.run());

    EXPECT_NE(out.str().find("찾을 수 없습니다"), std::string::npos);
}
