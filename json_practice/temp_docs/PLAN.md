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

```
main.cpp
  └── Menu::run()                   콘솔 메뉴 루프
        ├── Repository::create()    ← demo_build_and_serialize + demo_safe_access
        ├── Repository::readAll()   ← demo_to_flat_map
        ├── Repository::readById()  ← demo_safe_access (ID/키 값 검색)
        ├── Repository::update()    ← demo_safe_access + demo_build_and_serialize
        └── Repository::remove()    ← demo_safe_access
              └── JsonStorage::load() / save()   ← demo_parse_from_file
```

### 파일 구조

```
json_practice/
├── CLAUDE.md
├── temp_docs/
│   └── PLAN.md                 (이 파일)
├── include/
│   └── nlohmann/
│       └── json.hpp            (POC에서 복사)
├── src/
│   ├── main.cpp
│   ├── Employee.h              도메인 구조체
│   ├── JsonStorage.h / .cpp    파일 읽기/쓰기  (POC: demo_parse_from_file)
│   ├── Repository.h / .cpp     CRUD 로직
│   └── Menu.h / .cpp           콘솔 UI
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

### JsonStorage

```cpp
class JsonStorage {
public:
    explicit JsonStorage(const std::string& filePath);
    nlohmann::json load();           // 파일 없으면 빈 JSON 반환
    void           save(const nlohmann::json& data);
private:
    std::string filePath_;
};
```

### Repository

```cpp
class Repository {
public:
    explicit Repository(JsonStorage& storage);
    void                     create(const Employee& emp);       // Create
    std::vector<Employee>    readAll();                         // Read - 전체 목록
    std::optional<Employee>  readById(int id);                  // Read - ID 검색
    std::vector<Employee>    readByKey(const std::string& field,
                                       const std::string& value); // Read - 키 값 검색
    bool                     update(int id, const Employee& emp); // Update - 특정 필드 수정
    bool                     remove(int id);                    // Delete - 안전한 삭제
private:
    JsonStorage& storage_;
    int          nextId();
};
```

> `readByKey()` 추가: 과제 요구사항 "특정 ID/키 값으로 검색" 대응

### Menu

```cpp
class Menu {
public:
    explicit Menu(Repository& repo);
    void run();
private:
    void showList();        // Read - 전체 목록
    void searchRecord();    // Read - ID 또는 키 값 검색
    void addRecord();       // Create
    void editRecord();      // Update - 필드 선택 후 수정
    void deleteRecord();    // Delete - 삭제 전 확인 prompt
    Repository& repo_;
};
```

---

## 5. 구현 순서

| 단계 | 작업 | 파일 | POC 참조 |
|------|------|------|----------|
| 1 | nlohmann/json.hpp POC에서 복사 | `include/nlohmann/json.hpp` | - |
| 2 | Employee 구조체 정의 | `src/Employee.h` | - |
| 3 | JsonStorage 구현 (load/save) | `src/JsonStorage.h/.cpp` | `demo_parse_from_file` |
| 4 | Repository CRUD 구현 | `src/Repository.h/.cpp` | `demo_safe_access`, `demo_to_flat_map` |
| 5 | Menu 콘솔 UI 구현 | `src/Menu.h/.cpp` | - |
| 6 | main.cpp 진입점 연결 | `src/main.cpp` | - |
| 7 | vcxproj에 소스 파일 등록 | `json_practice.vcxproj` | - |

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
