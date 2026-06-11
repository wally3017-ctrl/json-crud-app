# Phase 2 — CRUD 핵심 로직 (Core Logic)

> 목표: Repository 클래스에 CRUD 로직을 구현하고, MockJsonStorage를 이용한 단위 테스트를 작성한다.
> POC의 `demo_safe_access()` / `demo_to_typed_map()` / `demo_to_flat_map()` 패턴을 계승한다.
> Phase 1의 `IJsonStorage` / `JsonStorage` 가 완성된 상태에서 진행한다.

## 작업 목록

| # | 분류 | 작업 | 파일 | 완료 |
|---|------|------|------|------|
| 1 | 테스트 | `MockJsonStorage` 정의 | `tests/MockJsonStorage.h` | [x] |
| 2 | 구현 | `Repository` 클래스 뼈대 | `src/Repository.h` / `src/Repository.cpp` | [x] |
| 3 | 구현 | `create()` 구현 | `src/Repository.cpp` | [x] |
| 4 | 구현 | `readAll()` 구현 | `src/Repository.cpp` | [x] |
| 5 | 구현 | `readById()` 구현 | `src/Repository.cpp` | [x] |
| 6 | 구현 | `readByKey()` 구현 | `src/Repository.cpp` | [x] |
| 7 | 구현 | `update()` 구현 | `src/Repository.cpp` | [x] |
| 8 | 구현 | `remove()` 구현 | `src/Repository.cpp` | [x] |
| 9 | 테스트 | `RepositoryTest` 작성 | `tests/RepositoryTest.cpp` | [x] |
| 10 | 빌드 | vcxproj에 Phase 2 소스 파일 등록 | `json_practice.vcxproj` / `json_practice_test.vcxproj` | [x] |

---

## 상세 구현

### Repository 인터페이스 (`src/Repository.h`)

```cpp
class Repository {
public:
    explicit Repository(IJsonStorage& storage);
    virtual ~Repository() = default;   // MockRepository 상속을 위해 필요

    virtual void                    create(const Employee& emp);
    virtual std::vector<Employee>   readAll();
    virtual std::optional<Employee> readById(int id);
    virtual std::vector<Employee>   readByKey(const std::string& field,
                                              const std::string& value);
    virtual bool                    update(int id, const Employee& emp);
    virtual bool                    remove(int id);

private:
    IJsonStorage& storage_;   // 인터페이스 참조 → 실제/Mock 모두 주입 가능
    int           nextId();

    static Employee        fromJson(const nlohmann::json& j);
    static nlohmann::json  toJson(const Employee& e);
};
```

### 각 메서드 구현 방침

| 메서드 | POC 참조 패턴 | 핵심 로직 |
|--------|--------------|-----------|
| `create` | `demo_build_and_serialize` | load → append → save |
| `readAll` | `demo_to_flat_map` | load → items() 순회 → vector 반환 |
| `readById` | `demo_safe_access` | `.contains()` + `.at()` 로 id 비교 |
| `readByKey` | `demo_safe_access` | field 존재 확인 후 value 비교 |
| `update` | `demo_safe_access` | id 탐색 → 필드 수정 → save |
| `remove` | `demo_safe_access` | id 탐색 → erase → save |

### JSON ↔ Employee 변환 (내부 헬퍼)

```cpp
static Employee fromJson(const nlohmann::json& j) {
    return { j.at("id"), j.at("name"), j.at("department"), j.at("salary") };
}
static nlohmann::json toJson(const Employee& e) {
    return { {"id", e.id}, {"name", e.name},
             {"department", e.department}, {"salary", e.salary} };
}
```

---

## 단위 테스트

### MockJsonStorage (`tests/MockJsonStorage.h`)

```cpp
#include <gmock/gmock.h>
#include "IJsonStorage.h"

class MockJsonStorage : public IJsonStorage {
public:
    MOCK_METHOD(nlohmann::json, load, (), (override));
    MOCK_METHOD(void, save, (const nlohmann::json&), (override));
};
```

### RepositoryTest (`tests/RepositoryTest.cpp`)

```cpp
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "MockJsonStorage.h"
#include "Repository.h"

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
// nextId()가 내부에서 load()를 1회 추가 호출하므로 총 2회 필요
TEST_F(RepositoryTest, CreateSavesNewEmployee) {
    EXPECT_CALL(mockStorage, load())
        .WillOnce(Return(emptyDb()))   // nextId() 호출용
        .WillOnce(Return(emptyDb()));  // create() 내부 load()
    EXPECT_CALL(mockStorage, save(_)).Times(1);

    Repository repo(mockStorage);
    repo.create({ 0, "김철수", "기획팀", 4000000 });
}

// readAll — 전체 레코드 반환 (2건 기준으로 테스트)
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
    EXPECT_EQ(result->department, "개발팀");
}

// readById — 없는 ID 조회 시 nullopt
TEST_F(RepositoryTest, ReadByIdReturnsNulloptWhenNotExists) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(emptyDb()));

    Repository repo(mockStorage);
    auto result = repo.readById(99);
    EXPECT_FALSE(result.has_value());
}

// readByKey — 부서명으로 검색 (2건 중 1건 히트)
TEST_F(RepositoryTest, ReadByKeyFiltersCorrectly) {
    EXPECT_CALL(mockStorage, load()).WillOnce(Return(twoRecordDb()));

    Repository repo(mockStorage);
    auto result = repo.readByKey("department", "기획팀");
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0].name, "김철수");
}

// update — 존재하는 ID 수정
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

// remove — 존재하는 ID 삭제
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
```

---

## 완료 기준 (Definition of Done)

- [x] `create` — 저장 후 `data/employees.json` 항목 추가 확인
- [x] `readAll` — 전체 목록 반환 확인
- [x] `readById` — 존재/비존재 ID 각각 동작 확인
- [x] `readByKey` — 필드 값 검색 확인
- [x] `update` — 특정 필드 수정 후 파일 반영 확인
- [x] `remove` — 삭제 후 파일에서 제거 확인
- [x] 단위 테스트 8개 모두 PASS

## 참조

- POC 함수: `demo_safe_access`, `demo_to_typed_map`, `demo_to_flat_map`, `demo_build_and_serialize`
- 과제 요구사항: `[CRA_AI] Day2_1_Agentic Engineering.pdf` p.33
- 선행 Phase: [PHASE1.md](PHASE1.md)
