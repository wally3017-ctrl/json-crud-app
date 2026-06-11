# JSON CRUD 콘솔 애플리케이션

## 프로젝트 개요

JSON 파일을 영구 저장소로 사용하는 C++ 콘솔 기반 CRUD(Create, Read, Update, Delete) 애플리케이션.

- **언어**: C++20
- **빌드 시스템**: MSBuild (Visual Studio 2022, toolset v145)
- **플랫폼**: Windows x64 / Win32
- **문자셋**: Unicode

## 빌드 방법

Visual Studio 2022에서 `json_practice.slnx`를 열어 빌드하거나, 개발자 명령 프롬프트에서:

```
msbuild json_practice.vcxproj /p:Configuration=Debug /p:Platform=x64
```

## 아키텍처

### 계층 구조

```
main.cpp              -- 진입점, 메뉴 루프
├── JsonStorage       -- JSON 파일 읽기/쓰기 (저수준 I/O)
├── Repository        -- CRUD 연산 (도메인 레코드 단위)
└── UI / Menu         -- 콘솔 입출력, 사용자 상호작용
```

### JSON 처리 방식

외부 라이브러리 없이 표준 라이브러리(`<fstream>`, `<sstream>`)만 사용하거나,
헤더 온리 라이브러리(nlohmann/json 등)를 사용하는 경우 `include/` 디렉터리에 배치.

## 파일 구조 (예정)

```
json_practice/
├── CLAUDE.md
├── json_practice.slnx
├── json_practice.vcxproj
├── src/
│   ├── main.cpp
│   ├── JsonStorage.h / .cpp
│   ├── Repository.h / .cpp
│   └── Menu.h / .cpp
├── include/           -- 서드파티 헤더 온리 라이브러리
└── data/
    └── records.json   -- 런타임 데이터 파일
```

## CRUD 기능 명세

| 기능   | 설명                                      |
|--------|-------------------------------------------|
| Create | 새 레코드를 입력받아 JSON 파일에 추가      |
| Read   | 전체 목록 출력 또는 ID로 단건 조회         |
| Update | ID로 레코드를 찾아 필드 값 수정            |
| Delete | ID로 레코드를 찾아 JSON 파일에서 제거      |

## 코딩 규칙

- C++20 기능 적극 활용 (`std::format`, ranges, concepts 등)
- 클래스/구조체명: `PascalCase`
- 함수/변수명: `camelCase`
- 상수: `UPPER_SNAKE_CASE`
- JSON 파싱 오류, 파일 미존재 등 예외는 `try/catch`로 처리
- `std::cout` 출력 시 한국어 지원을 위해 `SetConsoleOutputCP(CP_UTF8)` 사용

## 주의 사항

- `data/records.json`이 없으면 최초 실행 시 자동 생성
- 파일 동시 접근 보호는 현재 범위 밖 (단일 프로세스 가정)
- Debug 빌드에서 SDL 검사(`/sdl`) 활성화 상태 유지
