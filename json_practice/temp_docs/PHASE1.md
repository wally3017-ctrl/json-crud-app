# Phase 1 — 기반 구조 (Foundation)

> 목표: JSON I/O 레이어와 도메인 구조체를 구축하고, JsonStorage 단위 테스트를 작성한다.
> POC의 `demo_parse_from_file()` / `demo_build_and_serialize()` 패턴을 계승한다.

## 작업 목록

| # | 분류 | 작업 | 파일 | 완료 |
|---|------|------|------|------|
| 1 | 환경 | nlohmann/json.hpp POC 저장소에서 복사 | `include/nlohmann/json.hpp` | [x] |
| 2 | 환경 | vcpkg로 Google Test / Mock 설치 | vcpkg, `json_practice_test.vcxproj` | [x] |
| 3 | 구현 | `IJsonStorage` 인터페이스 정의 | `src/IJsonStorage.h` | [x] |
| 4 | 구현 | `Employee` 구조체 정의 | `src/Employee.h` | [x] |
| 5 | 구현 | `JsonStorage` 클래스 구현 | `src/JsonStorage.h` / `src/JsonStorage.cpp` | [x] |
| 6 | 구현 | main.cpp 최소 진입점 (빌드 확인용) | `src/main.cpp` | [x] |
| 7 | 테스트 | `JsonStorageTest` 작성 | `tests/JsonStorageTest.cpp` | [x] |
| 8 | 빌드 | vcxproj에 Phase 1 소스 파일 등록 | `json_practice.vcxproj` / `json_practice_test.vcxproj` | [x] |

---

## 테스트 환경 구성

### vcpkg로 Google Test / Mock 설치

```powershell
vcpkg install gtest:x64-windows
vcpkg integrate install
```

### 테스트 프로젝트 구성

- 별도 `json_practice_test.vcxproj` 생성 (Console Application)
- 링크 라이브러리: `gtest.lib`, `gmock.lib`, `gtest_main.lib`
- 본 프로젝트 `src/` 소스 공유 (main.cpp 제외)

---

## 상세 구현

### 1. `IJsonStorage` 인터페이스 (`src/IJsonStorage.h`)

> GMock으로 mock하기 위해 순수 가상 인터페이스를 추출한다.

```cpp
class IJsonStorage {
public:
    virtual ~IJsonStorage() = default;
    virtual nlohmann::json load() = 0;
    virtual void save(const nlohmann::json& data) = 0;
};
```

### 2. `Employee` 구조체 (`src/Employee.h`)

```cpp
struct Employee {
    int         id;
    std::string name;
    std::string department;
    int         salary;
};
```

### 3. `JsonStorage` 클래스 (`src/JsonStorage.h`)

```cpp
class JsonStorage : public IJsonStorage {
public:
    explicit JsonStorage(const std::string& filePath);
    nlohmann::json load() override;   // 파일 없으면 {"employees":[]} 반환
    void save(const nlohmann::json& data) override;
private:
    std::string filePath_;
};
```

**POC 참조**: `demo_parse_from_file()` → `std::ifstream >> j` 패턴
**POC 참조**: `demo_build_and_serialize()` → `.dump(4)` 직렬화 패턴
**예외 처리**: `nlohmann::json::exception`, `std::ios_base::failure`

### 4. 데이터 파일 초기 구조 (`data/employees.json`)

```json
{
  "employees": []
}
```

---

## 단위 테스트 (`tests/JsonStorageTest.cpp`)

```cpp
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <filesystem>
#include "JsonStorage.h"

class JsonStorageTest : public ::testing::Test {
protected:
    const std::string testFile = "test_employees.json";
    void TearDown() override {
        std::filesystem::remove(testFile);   // 테스트 후 임시 파일 제거
    }
};

// 파일이 없을 때 빈 구조 반환
TEST_F(JsonStorageTest, LoadReturnsEmptyWhenFileNotExists) {
    JsonStorage storage("nonexistent.json");
    auto j = storage.load();
    EXPECT_TRUE(j.contains("employees"));
    EXPECT_TRUE(j["employees"].empty());
}

// 저장 후 로드 시 동일 데이터 반환 (round-trip)
TEST_F(JsonStorageTest, SaveAndLoadRoundTrip) {
    JsonStorage storage(testFile);
    nlohmann::json data = { {"employees", {{ {"id",1}, {"name","홍길동"},
                                             {"department","개발팀"}, {"salary",5000000} }}} };
    storage.save(data);
    auto loaded = storage.load();
    EXPECT_EQ(loaded["employees"][0]["name"], "홍길동");
    EXPECT_EQ(loaded["employees"][0]["id"], 1);
}

// 저장된 파일이 4칸 들여쓰기 형식인지 확인
TEST_F(JsonStorageTest, SaveWritesPrettyJson) {
    JsonStorage storage(testFile);
    nlohmann::json data = { {"employees", nlohmann::json::array()} };
    storage.save(data);
    std::ifstream f(testFile);
    std::string content((std::istreambuf_iterator<char>(f)), {});
    EXPECT_NE(content.find("    "), std::string::npos);  // 4칸 들여쓰기 존재 확인
}
```

---

## 완료 기준 (Definition of Done)

- [x] 빌드 오류 없이 컴파일 성공 (Debug x64)
- [x] `JsonStorage::load()` — 파일 없을 때 빈 구조 반환 확인
- [x] `JsonStorage::save()` — 저장 후 파일 내용 육안 확인
- [x] `data/employees.json` 자동 생성 확인
- [x] 단위 테스트 3개 모두 PASS

## 참조

- POC 함수: `demo_parse_from_file`, `demo_build_and_serialize`, `demo_safe_access`
- 과제 요구사항: `[CRA_AI] Day2_1_Agentic Engineering.pdf` p.33
