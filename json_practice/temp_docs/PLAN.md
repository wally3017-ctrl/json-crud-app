# JSON CRUD 콘솔 애플리케이션 — 개발 계획

## 1. POC 참조 정보

**저장소**: https://github.com/SJin-Choi/json_library_poc

### POC에서 확인된 기술 스택

| 항목 | 내용 |
|------|------|
| JSON 라이브러리 | nlohmann/json (헤더 온리, `include/nlohmann/json.hpp`) |
| 표준 | C++20 |
| 빌드 | Visual Studio 2022, MSBuild (v145 toolset) |

### POC에서 추출할 패턴

| POC 함수 | 적용 위치 |
|----------|-----------|
| `demo_parse_from_file()` | `JsonStorage::load()` — JSON 파일 → 메모리 |
| `demo_build_and_serialize()` | `JsonStorage::save()` — 메모리 → JSON 파일 |
| `demo_to_typed_map()` | `Repository` 내부 레코드 보관 구조 |
| `demo_safe_access()` | 모든 JSON 필드 접근 시 `.contains()` + `.at()` 패턴 |
| `demo_parse_from_string()` | 사용자 입력값 검증 시 활용 가능 |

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

```
main.cpp
  └── Menu::run()               콘솔 메뉴 루프
        ├── Repository::create()
        ├── Repository::readAll()
        ├── Repository::readById()
        ├── Repository::update()
        └── Repository::remove()
              └── JsonStorage::load() / save()   파일 I/O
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
│   ├── JsonStorage.h / .cpp    파일 읽기/쓰기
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
    void             create(const Employee& emp);
    std::vector<Employee> readAll();
    std::optional<Employee> readById(int id);
    bool             update(int id, const Employee& emp);
    bool             remove(int id);
private:
    JsonStorage& storage_;
    int          nextId();
};
```

### Menu

```cpp
class Menu {
public:
    explicit Menu(Repository& repo);
    void run();
private:
    void showList();
    void showDetail();
    void addRecord();
    void editRecord();
    void deleteRecord();
    Repository& repo_;
};
```

---

## 5. 구현 순서

| 단계 | 작업 | 파일 |
|------|------|------|
| 1 | nlohmann/json.hpp POC에서 복사 | `include/nlohmann/json.hpp` |
| 2 | Employee 구조체 정의 | `src/Employee.h` |
| 3 | JsonStorage 구현 (load/save) | `src/JsonStorage.h/.cpp` |
| 4 | Repository CRUD 구현 | `src/Repository.h/.cpp` |
| 5 | Menu 콘솔 UI 구현 | `src/Menu.h/.cpp` |
| 6 | main.cpp 진입점 연결 | `src/main.cpp` |
| 7 | vcxproj에 소스 파일 등록 | `json_practice.vcxproj` |

---

## 6. 콘솔 메뉴 흐름

```
=== 직원 관리 시스템 ===
1. 전체 목록 조회
2. 직원 상세 조회 (ID)
3. 직원 추가
4. 직원 수정
5. 직원 삭제
0. 종료
선택 > _
```

---

## 7. 핵심 구현 규칙 (POC 기반)

1. **파일 접근**: `std::ifstream` / `std::ofstream` — POC `demo_parse_from_file()` 패턴 그대로 사용
2. **필드 접근**: 반드시 `.contains()` 확인 후 `.at()` — POC `demo_safe_access()` 패턴
3. **직렬화**: `.dump(4)` (4칸 들여쓰기) — POC `demo_build_and_serialize()` 패턴
4. **예외 처리**: `nlohmann::json::exception` 및 `std::ios_base::failure` catch
5. **한국어 출력**: `SetConsoleOutputCP(CP_UTF8)` — main.cpp 최상단
