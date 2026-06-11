# JSON CRUD 콘솔 애플리케이션 — 개발 계획

## 0. 과제 요구사항 (Day2_1_Agentic Engineering.pdf p.33)

> **[도전] PoC 활용하여 Application 개발**
> 기존에 진행했던 PoC(Proof of Concept) 코드의 구조와 로직을 참고하여,
> 데이터를 JSON 파일로 관리하는 CRUD 콘솔 애플리케이션을 개발한다.

### 핵심 제약

- **PoC에서 사용된 코드 구조를 유지한 상태로** CRUD 구현
  → POC의 함수/파일 구성 방식을 그대로 계승해야 함

### CRUD 기능 명세 (과제 원문)

| 기능 | 요구사항 원문 |
|------|--------------|
| Create | 새로운 데이터를 입력받아 JSON 파일에 저장 |
| Read | 전체 목록 보기 및 특정 ID/키 값으로 검색 기능 |
| Update | 기존 데이터를 선택하여 특정 필드 수정 |
| Delete | 특정 데이터를 안전하게 삭제 |

---

## 1. POC 참조 정보

**저장소**: https://github.com/SJin-Choi/json_library_poc

### POC에서 확인된 기술 스택

| 항목 | 내용 |
|------|------|
| JSON 라이브러리 | nlohmann/json (헤더 온리, `include/nlohmann/json.hpp`) |
| 표준 | C++20 |
| 빌드 | Visual Studio 2022, MSBuild (v145 toolset) |

### POC 함수 → 애플리케이션 적용 매핑

| POC 함수 | 역할 | 적용 위치 |
|----------|------|-----------|
| `demo_parse_from_file()` | 파일에서 JSON 로드 | `JsonStorage::load()` |
| `demo_build_and_serialize()` | JSON 생성 및 파일 저장 | `JsonStorage::save()` |
| `demo_to_typed_map()` | 타입 보존 맵 변환 | `Repository` 내부 레코드 관리 |
| `demo_safe_access()` | 안전한 필드 접근 | 모든 JSON 필드 접근 시 공통 적용 |
| `demo_parse_from_string()` | 문자열 파싱 | 사용자 입력값 검증 |
| `demo_to_flat_map()` | 플랫 맵 변환 | Read 결과 출력 포맷팅 |

---

## 2. 도메인 모델

관리 대상: **직원(Employee)** 레코드

```json
{
  "employees": [
    {
      "id": 1,
      "name": "홍길동",
      "department": "개발팀",
      "salary": 5000000
    }
  ]
}
```

| 필드 | 타입 | 설명 |
|------|------|------|
| id | int | 자동 증가, 고유 식별자 |
| name | string | 직원 이름 |
| department | string | 부서명 |
| salary | int | 급여 (원) |

---

## 3. 아키텍처 설계

POC의 단일 `main.cpp` 구조를 역할별로 분리하되, POC 패턴을 그대로 계승한다.
GMock 테스트를 위해 `IJsonStorage` 인터페이스를 추출하여 의존성 주입 구조를 사용한다.

```
main.cpp
  └── Menu::run()                   콘솔 메뉴 루프
        ├── Repository::create()    ← demo_build_and_serialize + demo_safe_access
        ├── Repository::readAll()   ← demo_to_flat_map
        ├── Repository::readById()  ← demo_safe_access (ID/키 값 검색)
        ├── Repository::update()    ← demo_safe_access + demo_build_and_serialize
        └── Repository::remove()    ← demo_safe_access
              └── IJsonStorage (인터페이스)
                    ├── JsonStorage::load() / save()   ← demo_parse_from_file (실제)
                    └── MockJsonStorage                ← GMock (테스트용)
```

### 파일 구조

```
json_practice/
├── CLAUDE.md
├── README.md
├── temp_docs/
│   ├── PLAN.md                 (이 파일)
│   ├── PHASE1.md
│   ├── PHASE2.md
│   └── PHASE3.md
├── include/
│   └── nlohmann/
│       └── json.hpp            (POC에서 복사)
├── src/
│   ├── main.cpp
│   ├── Employee.h              도메인 구조체
│   ├── IJsonStorage.h          인터페이스 (GMock 대응)
│   ├── JsonStorage.h / .cpp    파일 읽기/쓰기  (POC: demo_parse_from_file)
│   ├── Repository.h / .cpp     CRUD 로직
│   └── Menu.h / .cpp           콘솔 UI (in_/out_ 주입으로 테스트 가능)
├── tests/
│   ├── test_main.cpp           Google Test 진입점 (InitGoogleTest + RUN_ALL_TESTS)
│   ├── MockJsonStorage.h       GMock — JsonStorage mock
│   ├── MockRepository.h        GMock — Repository mock
│   ├── JsonStorageTest.cpp     Phase 1 단위 테스트
│   ├── RepositoryTest.cpp      Phase 2 단위 테스트
│   ├── MenuTest.cpp            Phase 3 단위 테스트
│   └── IntegrationTest.cpp     Phase 3 통합 테스트
└── data/
    └── employees.json          런타임 데이터
```

---

## 4. 클래스 설계

### Employee (구조체)

```cpp
struct Employee {
    int         id;
    std::string name;
    std::string department;
    int         salary;
};
```

### IJsonStorage (인터페이스)

```cpp
class IJsonStorage {
public:
    virtual ~IJsonStorage() = default;
    virtual nlohmann::json load() = 0;
    virtual void save(const nlohmann::json& data) = 0;
};
```

> GMock으로 mock하기 위해 순수 가상 인터페이스 추출 — `JsonStorage`와 `MockJsonStorage` 모두 구현

### JsonStorage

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

### Repository

```cpp
class Repository {
public:
    explicit Repository(IJsonStorage& storage);
    virtual ~Repository() = default;   // MockRepository 상속 대응

    virtual void                     create(const Employee& emp);
    virtual std::vector<Employee>    readAll();
    virtual std::optional<Employee>  readById(int id);
    virtual std::vector<Employee>    readByKey(const std::string& field,
                                               const std::string& value);
    virtual bool                     update(int id, const Employee& emp);
    virtual bool                     remove(int id);
private:
    IJsonStorage& storage_;
    int           nextId();

    static Employee        fromJson(const nlohmann::json& j);
    static nlohmann::json  toJson(const Employee& e);
};
```

> `readByKey()` 추가: 과제 요구사항 "특정 ID/키 값으로 검색" 대응
> `virtual` 키워드: `MockRepository`가 상속으로 각 메서드를 override 할 수 있도록 적용

### Menu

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
    void printEmployee(const Employee& e);   // 공통 직원 정보 출력 헬퍼
    Repository&   repo_;
    std::istream& in_;    // 테스트 시 std::istringstream 주입
    std::ostream& out_;   // 테스트 시 std::ostringstream 주입
};
```

> `in_` / `out_` 의존성 주입: 단위 테스트에서 실제 콘솔 없이 입출력 검증 가능

---

## 5. 구현 순서 및 Phase 계획

개발은 3개의 Phase로 나누어 진행한다. 각 Phase는 이전 Phase 완료 후 시작한다.

| Phase | 목표 | 상세 계획 |
|-------|------|-----------|
| **Phase 1** | 기반 구조 (Foundation) | [PHASE1.md](PHASE1.md) |
| **Phase 2** | CRUD 핵심 로직 (Core Logic) | [PHASE2.md](PHASE2.md) |
| **Phase 3** | 콘솔 UI 및 통합 (UI & Integration) | [PHASE3.md](PHASE3.md) |

### Phase별 작업 요약

| 단계 | Phase | 분류 | 작업 | 파일 |
|------|-------|------|------|------|
| 1 | Phase 1 | 환경 | vcpkg Google Test/Mock 설치 | vcpkg |
| 2 | Phase 1 | 환경 | nlohmann/json.hpp POC에서 복사 | `include/nlohmann/json.hpp` |
| 3 | Phase 1 | 구현 | `IJsonStorage` 인터페이스 정의 | `src/IJsonStorage.h` |
| 4 | Phase 1 | 구현 | Employee 구조체, JsonStorage 구현 | `src/Employee.h`, `src/JsonStorage.h/.cpp` |
| 5 | Phase 1 | 테스트 | JsonStorageTest (3개) | `tests/JsonStorageTest.cpp` |
| 6 | Phase 2 | 구현 | Repository CRUD 구현 | `src/Repository.h/.cpp` |
| 7 | Phase 2 | 테스트 | MockJsonStorage + RepositoryTest (8개) | `tests/MockJsonStorage.h`, `tests/RepositoryTest.cpp` |
| 8 | Phase 3 | 구현 | Menu 콘솔 UI, main.cpp 통합 | `src/Menu.h/.cpp`, `src/main.cpp` |
| 9 | Phase 3 | 테스트 | MockRepository + MenuTest (3개) | `tests/MockRepository.h`, `tests/MenuTest.cpp` |
| 10 | Phase 3 | 테스트 | IntegrationTest — 전체 CRUD 흐름 (1개) | `tests/IntegrationTest.cpp` |

---

## 6. 콘솔 메뉴 흐름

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

### Update 흐름 (특정 필드 수정)

```
수정할 직원 ID 입력: 1
--- 현재 정보 ---
  이름: 홍길동  |  부서: 개발팀  |  급여: 5000000

수정할 필드 선택:
  1. 이름  2. 부서  3. 급여
선택 > _
```

### Delete 흐름 (안전한 삭제)

```
삭제할 직원 ID 입력: 1
--- 삭제 대상 ---
  이름: 홍길동  |  부서: 개발팀  |  급여: 5000000

정말 삭제하시겠습니까? (y/N) > _
```

---

## 7. 핵심 구현 규칙 (POC 기반)

1. **파일 접근**: `std::ifstream` / `std::ofstream` — POC `demo_parse_from_file()` 패턴 그대로 사용
2. **필드 접근**: 반드시 `.contains()` 확인 후 `.at()` — POC `demo_safe_access()` 패턴
3. **직렬화**: `.dump(4)` (4칸 들여쓰기) — POC `demo_build_and_serialize()` 패턴
4. **예외 처리**: `nlohmann::json::exception` 및 `std::ios_base::failure` catch
5. **한국어 출력**: `SetConsoleOutputCP(CP_UTF8)` — main.cpp 최상단
6. **안전한 삭제**: Delete 전 대상 레코드 출력 후 사용자 확인(y/N) — 과제 요구사항
7. **키 값 검색**: `readByKey(field, value)` — 과제 요구사항 "특정 ID/키 값으로 검색" 대응

---

## 8. 테스트 전략

### 테스트 프레임워크

| 항목 | 내용 |
|------|------|
| 프레임워크 | Google Test + Google Mock (gtest / gmock) |
| 설치 방법 | `vcpkg install gtest:x64-windows` |
| 테스트 프로젝트 | `json_practice_test.vcxproj` (별도 Console Application) |

### 테스트 유형별 전략

| 유형 | 대상 | Mock 사용 | 파일 I/O |
|------|------|-----------|----------|
| 단위 테스트 | JsonStorage | 없음 | 임시 파일 사용 후 `TearDown`에서 삭제 |
| 단위 테스트 | Repository | `MockJsonStorage` | 없음 (mock이 대체) |
| 단위 테스트 | Menu | `MockRepository` | 없음 (`istringstream` / `ostringstream` 주입) |
| 통합 테스트 | 전체 흐름 | 없음 | 임시 파일 사용 후 `TearDown`에서 삭제 |

### 테스트 수량 계획

| Phase | 테스트 파일 | 테스트 수 |
|-------|------------|----------|
| Phase 1 | `JsonStorageTest.cpp` | 3개 |
| Phase 2 | `RepositoryTest.cpp` | 8개 |
| Phase 3 | `MenuTest.cpp` | 3개 |
| Phase 3 | `IntegrationTest.cpp` | 1개 |
| **합계** | | **15개** |
