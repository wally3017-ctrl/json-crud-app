# JSON CRUD 콘솔 애플리케이션

데이터를 JSON 파일로 관리하는 C++20 콘솔 기반 CRUD 애플리케이션.

> 과제 출처: `[CRA_AI] Day2_1_Agentic Engineering.pdf` p.33
> POC 참조: https://github.com/SJin-Choi/json_library_poc

## 기술 스택

| 항목 | 내용 |
|------|------|
| 언어 | C++20 |
| JSON 라이브러리 | nlohmann/json (헤더 온리) |
| 테스트 프레임워크 | Google Test / Google Mock (vcpkg) |
| 빌드 | Visual Studio 2022, MSBuild (v145) |
| 플랫폼 | Windows x64 |

## 빌드 방법

### 애플리케이션

Visual Studio 2022에서 `json_practice.slnx`를 열어 빌드하거나:

```powershell
msbuild json_practice.vcxproj /p:Configuration=Debug /p:Platform=x64
```

### 테스트

```powershell
# Google Test/Mock 설치 (최초 1회)
vcpkg install gtest:x64-windows
vcpkg integrate install

# 테스트 빌드 및 실행
msbuild json_practice_test.vcxproj /p:Configuration=Debug /p:Platform=x64
.\x64\Debug\json_practice_test.exe
```

## 기능

| 기능 | 설명 |
|------|------|
| Create | 새로운 직원 데이터를 입력받아 JSON 파일에 저장 |
| Read | 전체 목록 조회 및 ID / 필드 값으로 검색 |
| Update | 기존 직원을 선택하여 특정 필드 수정 |
| Delete | 확인 절차를 거쳐 안전하게 삭제 |

## 개발 계획

전체 계획: [temp_docs/PLAN.md](temp_docs/PLAN.md)

### Phase 구성

```
Phase 1 ──────► Phase 2 ──────► Phase 3
기반 구조         CRUD 로직        UI & 통합
IJsonStorage      Repository       Menu
JsonStorage       MockJsonStorage   MockRepository
JsonStorageTest   RepositoryTest   MenuTest
                                   IntegrationTest
```

| Phase | 목표 | 테스트 | 상세 |
|-------|------|--------|------|
| [Phase 1](temp_docs/PHASE1.md) | 기반 구조 (Foundation) | JsonStorageTest (3개) | IJsonStorage 인터페이스, JsonStorage I/O |
| [Phase 2](temp_docs/PHASE2.md) | CRUD 핵심 로직 (Core Logic) | RepositoryTest (8개) | MockJsonStorage, Repository 전체 메서드 |
| [Phase 3](temp_docs/PHASE3.md) | 콘솔 UI 및 통합 (UI & Integration) | MenuTest (3개) + IntegrationTest (1개) | Menu UI, main.cpp, 전체 흐름 통합 테스트 |

### 테스트 전략 요약

| 대상 | 방식 | Mock |
|------|------|------|
| JsonStorage | 단위 테스트 (임시 파일) | — |
| Repository | 단위 테스트 | `MockJsonStorage` |
| Menu | 단위 테스트 (stream 주입) | `MockRepository` |
| 전체 흐름 | 통합 테스트 (임시 파일) | — |

## 프로젝트 구조 (완성 후)

```
json_practice/
├── README.md
├── CLAUDE.md
├── include/
│   └── nlohmann/json.hpp
├── src/
│   ├── main.cpp
│   ├── Employee.h
│   ├── IJsonStorage.h          ← GMock 대응 인터페이스
│   ├── JsonStorage.h / .cpp
│   ├── Repository.h / .cpp
│   └── Menu.h / .cpp
├── tests/
│   ├── test_main.cpp
│   ├── MockJsonStorage.h
│   ├── MockRepository.h
│   ├── JsonStorageTest.cpp
│   ├── RepositoryTest.cpp
│   ├── MenuTest.cpp
│   └── IntegrationTest.cpp
├── data/
│   └── employees.json
└── temp_docs/
    ├── PLAN.md
    ├── PHASE1.md
    ├── PHASE2.md
    └── PHASE3.md
```
