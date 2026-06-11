# Phase 3 — 콘솔 UI 및 통합 (UI & Integration)

> 목표: Menu 클래스를 구현하고 전체 애플리케이션을 통합·완성한다. 통합 테스트를 작성한다.
> Phase 2의 Repository가 완성된 상태에서 진행한다.

## 작업 목록

| # | 분류 | 작업 | 파일 | 완료 |
|---|------|------|------|------|
| 1 | 구현 | Menu 클래스 뼈대 및 메인 루프 | `src/Menu.h` / `src/Menu.cpp` | [ ] |
| 2 | 구현 | `showList()` (전체 목록 출력) | `src/Menu.cpp` | [ ] |
| 3 | 구현 | `searchRecord()` (ID / 키 값 검색) | `src/Menu.cpp` | [ ] |
| 4 | 구현 | `addRecord()` (직원 추가) | `src/Menu.cpp` | [ ] |
| 5 | 구현 | `editRecord()` (필드 선택 후 수정) | `src/Menu.cpp` | [ ] |
| 6 | 구현 | `deleteRecord()` (확인 prompt 포함) | `src/Menu.cpp` | [ ] |
| 7 | 구현 | main.cpp 최종 통합 | `src/main.cpp` | [ ] |
| 8 | 테스트 | `MockRepository` 정의 | `tests/MockRepository.h` | [ ] |
| 9 | 테스트 | `MenuTest` 작성 (cout/cin 리다이렉션) | `tests/MenuTest.cpp` | [ ] |
| 10 | 테스트 | `IntegrationTest` 작성 (실제 파일 I/O) | `tests/IntegrationTest.cpp` | [ ] |
| 11 | 빌드 | vcxproj에 Phase 3 소스 파일 등록 | `json_practice.vcxproj` / `json_practice_test.vcxproj` | [ ] |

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
#include <gmock/gmock.h>
#include "Repository.h"

class MockRepository : public Repository {
public:
    MockRepository(IJsonStorage& s) : Repository(s) {}
    MOCK_METHOD(void,                    create,     (const Employee&), ());
    MOCK_METHOD(std::vector<Employee>,   readAll,    (), ());
    MOCK_METHOD(std::optional<Employee>, readById,   (int), ());
    MOCK_METHOD(std::vector<Employee>,   readByKey,  (const std::string&, const std::string&), ());
    MOCK_METHOD(bool,                    update,     (int, const Employee&), ());
    MOCK_METHOD(bool,                    remove,     (int), ());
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

// 전체 목록 조회 — Repository::readAll 호출 확인
TEST_F(MenuTest, ShowListCallsReadAll) {
    EXPECT_CALL(mockRepo, readAll())
        .WillOnce(Return(std::vector<Employee>{}));

    std::istringstream in("1\n0\n");   // 메뉴 선택: 1 → 목록, 0 → 종료
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();
}

// 직원 추가 — Repository::create 호출 확인
TEST_F(MenuTest, AddRecordCallsCreate) {
    EXPECT_CALL(mockRepo, create(_)).Times(1);

    std::istringstream in("3\n김영희\n마케팅팀\n3500000\n0\n");
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();
}

// 삭제 취소 — y 아닌 입력 시 remove 미호출
TEST_F(MenuTest, DeleteCancelledWhenNotConfirmed) {
    Employee emp{ 1, "홍길동", "개발팀", 5000000 };
    EXPECT_CALL(mockRepo, readById(1)).WillOnce(Return(emp));
    EXPECT_CALL(mockRepo, remove(_)).Times(0);   // 호출되면 안 됨

    std::istringstream in("5\n1\nN\n0\n");
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();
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

// Create → ReadAll → Update → Delete 전체 흐름
TEST_F(IntegrationTest, FullCrudFlow) {
    JsonStorage storage(testFile);
    Repository  repo(storage);

    // Create
    repo.create({ 0, "홍길동", "개발팀", 5000000 });
    repo.create({ 0, "김철수", "기획팀", 4000000 });

    // ReadAll
    auto all = repo.readAll();
    ASSERT_EQ(all.size(), 2u);

    // ReadById
    auto found = repo.readById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "홍길동");

    // ReadByKey
    auto filtered = repo.readByKey("department", "기획팀");
    ASSERT_EQ(filtered.size(), 1u);
    EXPECT_EQ(filtered[0].name, "김철수");

    // Update
    bool updated = repo.update(1, { 1, "홍길동", "인프라팀", 6000000 });
    ASSERT_TRUE(updated);
    EXPECT_EQ(repo.readById(1)->department, "인프라팀");

    // Delete
    bool removed = repo.remove(2);
    ASSERT_TRUE(removed);
    EXPECT_EQ(repo.readAll().size(), 1u);
}
```

---

## 완료 기준 (Definition of Done)

- [ ] 전체 빌드 성공 (Debug x64, Release x64)
- [ ] 메뉴 루프 정상 작동 및 0 입력 시 종료
- [ ] 전체 목록 조회 — 테이블 형식 출력 확인
- [ ] ID 검색 / 필드 검색 각각 동작 확인
- [ ] 직원 추가 후 JSON 파일 반영 확인
- [ ] 수정 — 필드 선택 후 값 변경 확인
- [ ] 삭제 — y 입력 시 삭제, N 입력 시 취소 확인
- [ ] 한국어 콘솔 출력 깨짐 없음 확인
- [ ] MenuTest 3개 PASS
- [ ] IntegrationTest 1개 PASS (전체 CRUD 흐름)

## 참조

- 과제 요구사항: `[CRA_AI] Day2_1_Agentic Engineering.pdf` p.33
- 선행 Phase: [PHASE1.md](PHASE1.md) → [PHASE2.md](PHASE2.md)
