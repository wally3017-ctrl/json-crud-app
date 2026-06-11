# Phase 3 — 콘솔 UI 및 통합 (UI & Integration)

> 목표: Menu 클래스를 구현하고 전체 애플리케이션을 통합·완성한다. 통합 테스트를 작성한다.
> Phase 2의 Repository가 완성된 상태에서 진행한다.

## 작업 목록

| # | 분류 | 작업 | 파일 | 완료 |
|---|------|------|------|------|
| 1 | 구현 | Menu 클래스 뼈대 및 메인 루프 | `src/Menu.h` / `src/Menu.cpp` | [x] |
| 2 | 구현 | `showList()` (전체 목록 출력) | `src/Menu.cpp` | [x] |
| 3 | 구현 | `searchRecord()` (ID / 키 값 검색) | `src/Menu.cpp` | [x] |
| 4 | 구현 | `addRecord()` (직원 추가) | `src/Menu.cpp` | [x] |
| 5 | 구현 | `editRecord()` (필드 선택 후 수정) | `src/Menu.cpp` | [x] |
| 6 | 구현 | `deleteRecord()` (확인 prompt 포함) | `src/Menu.cpp` | [x] |
| 7 | 구현 | main.cpp 최종 통합 | `src/main.cpp` | [x] |
| 8 | 테스트 | `MockRepository` 정의 | `tests/MockRepository.h` | [x] |
| 9 | 테스트 | `MenuTest` 작성 (cout/cin 리다이렉션) | `tests/MenuTest.cpp` | [x] |
| 10 | 테스트 | `IntegrationTest` 작성 (실제 파일 I/O) | `tests/IntegrationTest.cpp` | [x] |
| 11 | 빌드 | vcxproj에 Phase 3 소스 파일 등록 | `json_practice.vcxproj` / `json_practice_test.vcxproj` | [x] |

---

## 상세 구현

### Menu 인터페이스 (`src/Menu.h`)

```cpp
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
    void printEmployee(const Employee& e);   // 공통 출력 헬퍼
    Repository&   repo_;
    std::istream& in_;    // 테스트 시 std::istringstream 주입
    std::ostream& out_;   // 테스트 시 std::ostringstream 주입
};
```

> `in_` / `out_` 주입: 단위 테스트에서 cin/cout 없이 입출력 검증 가능

### 메인 메뉴 (`run()`)

```
=== 직원 관리 시스템 ===
1. 전체 목록 조회
2. 직원 검색 (ID 또는 필드 값)
3. 직원 추가
4. 직원 수정 (필드 선택)
5. 직원 삭제
0. 종료
선택 > _
```

### 수정 흐름 (`editRecord()`)

```
수정할 직원 ID 입력: 1
--- 현재 정보 ---
  이름: 홍길동  |  부서: 개발팀  |  급여: 5000000

수정할 필드 선택:
  1. 이름  2. 부서  3. 급여
선택 > _
새 값 입력 > _
```

### 삭제 흐름 (`deleteRecord()`) — 안전한 삭제

```
삭제할 직원 ID 입력: 1
--- 삭제 대상 ---
  이름: 홍길동  |  부서: 개발팀  |  급여: 5000000

정말 삭제하시겠습니까? (y/N) > _
```

### main.cpp 구조

```cpp
#include <windows.h>
int main() {
    SetConsoleOutputCP(CP_UTF8);
    JsonStorage storage("data/employees.json");
    Repository  repo(storage);
    Menu        menu(repo);
    menu.run();
    return 0;
}
```

---

## 단위 테스트

### MockRepository (`tests/MockRepository.h`)

```cpp
#pragma once
#include <gmock/gmock.h>
#include "../src/Repository.h"
#include "MockJsonStorage.h"

class MockRepository : public Repository {
public:
    explicit MockRepository(IJsonStorage& storage) : Repository(storage) {}

    MOCK_METHOD(void,                    create,    (const Employee& emp),                                 (override));
    MOCK_METHOD(std::vector<Employee>,   readAll,   (),                                                    (override));
    MOCK_METHOD(std::optional<Employee>, readById,  (int id),                                              (override));
    MOCK_METHOD(std::vector<Employee>,   readByKey, (const std::string& field, const std::string& value),  (override));
    MOCK_METHOD(bool,                    update,    (int id, const Employee& emp),                         (override));
    MOCK_METHOD(bool,                    remove,    (int id),                                              (override));
};
```

### MenuTest (`tests/MenuTest.cpp`)

```cpp
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <sstream>
#include "MockJsonStorage.h"
#include "MockRepository.h"
#include "Menu.h"

using ::testing::Return;

class MenuTest : public ::testing::Test {
protected:
    MockJsonStorage  mockStorage;
    MockRepository   mockRepo{ mockStorage };
};

// 전체 목록 조회 — readAll() 1회 호출 + 빈 목록 메시지 확인
TEST_F(MenuTest, ShowListCallsReadAll) {
    EXPECT_CALL(mockRepo, readAll())
        .WillOnce(Return(std::vector<Employee>{}));

    std::istringstream in("1\n0\n");
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();

    EXPECT_NE(out.str().find("등록된 직원이 없습니다"), std::string::npos);
}

// 직원 추가 — create() 1회 호출 + 등록 메시지 확인
TEST_F(MenuTest, AddRecordCallsCreate) {
    EXPECT_CALL(mockRepo, create(_)).Times(1);

    std::istringstream in("3\n김영희\n마케팅팀\n3500000\n0\n");
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();

    EXPECT_NE(out.str().find("등록되었습니다"), std::string::npos);
}

// 삭제 취소 — y 외 입력 시 remove() 미호출 + 취소 메시지 확인
TEST_F(MenuTest, DeleteCancelledWhenNotConfirmed) {
    Employee emp{ 1, "홍길동", "개발팀", 5000000 };
    EXPECT_CALL(mockRepo, readById(1)).WillOnce(Return(emp));
    EXPECT_CALL(mockRepo, remove(_)).Times(0);

    std::istringstream in("5\n1\nN\n0\n");
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();

    EXPECT_NE(out.str().find("취소되었습니다"), std::string::npos);
}
```

### IntegrationTest (`tests/IntegrationTest.cpp`)

```cpp
#include <gtest/gtest.h>
#include <filesystem>
#include "JsonStorage.h"
#include "Repository.h"

class IntegrationTest : public ::testing::Test {
protected:
    const std::string testFile = "test_integration.json";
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

    // ReadByKey — 급여 검색 (int 필드 — dump() 비교로 타입 무관 지원)
    auto bySalary = repo.readByKey("salary", "5000000");
    ASSERT_EQ(bySalary.size(), 1u);
    EXPECT_EQ(bySalary[0].name, "홍길동");

    // Update — 존재하는 ID
    bool updated = repo.update(1, { 1, "홍길동", "인프라팀", 6000000 });
    ASSERT_TRUE(updated);
    EXPECT_EQ(repo.readById(1)->department, "인프라팀");
    EXPECT_EQ(repo.readById(1)->salary,     6000000);

    // Update — 없는 ID
    EXPECT_FALSE(repo.update(99, { 99, "없음", "없음", 0 }));

    // Delete — 존재하는 ID
    bool removed = repo.remove(2);
    ASSERT_TRUE(removed);
    EXPECT_EQ(repo.readAll().size(), 1u);

    // Delete — 없는 ID
    EXPECT_FALSE(repo.remove(99));
}
```

---

## 완료 기준 (Definition of Done)

- [x] 전체 빌드 성공 (Debug x64, Release x64)
- [x] 메뉴 루프 정상 작동 및 0 입력 시 종료
- [x] 전체 목록 조회 — 테이블 형식 출력 확인
- [x] ID 검색 / 필드 검색 각각 동작 확인
- [x] 직원 추가 후 JSON 파일 반영 확인
- [x] 수정 — 필드 선택 후 값 변경 확인
- [x] 삭제 — y 입력 시 삭제, N 입력 시 취소 확인
- [x] 한국어 콘솔 출력 깨짐 없음 확인
- [x] MenuTest 3개 PASS
- [x] IntegrationTest 1개 PASS (전체 CRUD 흐름)

## 참조

- 과제 요구사항: `[CRA_AI] Day2_1_Agentic Engineering.pdf` p.33
- 선행 Phase: [PHASE1.md](PHASE1.md) → [PHASE2.md](PHASE2.md)
