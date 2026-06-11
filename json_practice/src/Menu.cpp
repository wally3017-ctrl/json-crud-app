#include "Menu.h"
#include <string>

Menu::Menu(Repository& repo, std::istream& in, std::ostream& out)
    : repo_(repo), in_(in), out_(out) {}

void Menu::printEmployee(const Employee& e) {
    out_ << "  [" << e.id << "] "
         << e.name << "  |  "
         << e.department << "  |  "
         << e.salary << "원\n";
}

void Menu::run() {
    int choice = -1;
    do {
        out_ << "\n=== 직원 관리 시스템 ===\n"
             << "1. 전체 목록 조회\n"
             << "2. 직원 검색 (ID 또는 필드 값)\n"
             << "3. 직원 추가\n"
             << "4. 직원 수정 (필드 선택)\n"
             << "5. 직원 삭제\n"
             << "0. 종료\n"
             << "선택 > ";
        in_ >> choice;
        in_.ignore();

        switch (choice) {
        case 1: showList();     break;
        case 2: searchRecord(); break;
        case 3: addRecord();    break;
        case 4: editRecord();   break;
        case 5: deleteRecord(); break;
        case 0:                 break;
        default: out_ << "올바른 메뉴를 선택해 주세요.\n";
        }
    } while (choice != 0);

    out_ << "프로그램을 종료합니다.\n";
}

// ─── 1. 전체 목록 조회 ────────────────────────────────────────────────────────

void Menu::showList() {
    auto list = repo_.readAll();
    if (list.empty()) {
        out_ << "등록된 직원이 없습니다.\n";
        return;
    }
    out_ << "\n[전체 목록]\n"
         << std::string(50, '-') << "\n";
    for (const auto& e : list) {
        printEmployee(e);
    }
    out_ << std::string(50, '-') << "\n"
         << "총 " << list.size() << "명\n";
}

// ─── 2. 검색 ─────────────────────────────────────────────────────────────────

void Menu::searchRecord() {
    out_ << "검색 방법:  1.ID  2.이름  3.부서  4.급여\n선택 > ";
    int choice;
    in_ >> choice;
    in_.ignore();

    if (choice == 1) {
        out_ << "ID 입력: ";
        int id;
        in_ >> id;
        in_.ignore();
        auto result = repo_.readById(id);
        if (result) {
            printEmployee(*result);
        } else {
            out_ << "해당 직원을 찾을 수 없습니다.\n";
        }
        return;
    }

    std::string field;
    if      (choice == 2) field = "name";
    else if (choice == 3) field = "department";
    else if (choice == 4) field = "salary";
    else { out_ << "올바른 선택이 아닙니다.\n"; return; }

    out_ << "검색어 입력: ";
    std::string value;
    std::getline(in_, value);

    auto results = repo_.readByKey(field, value);
    if (results.empty()) {
        out_ << "검색 결과가 없습니다.\n";
    } else {
        out_ << "\n[검색 결과]\n";
        for (const auto& e : results) printEmployee(e);
    }
}

// ─── 3. 직원 추가 ─────────────────────────────────────────────────────────────

void Menu::addRecord() {
    Employee emp{};
    out_ << "이름 입력: ";
    std::getline(in_, emp.name);
    out_ << "부서 입력: ";
    std::getline(in_, emp.department);
    out_ << "급여 입력: ";
    in_ >> emp.salary;
    in_.ignore();

    repo_.create(emp);
    out_ << "등록되었습니다.\n";
}

// ─── 4. 직원 수정 ─────────────────────────────────────────────────────────────

void Menu::editRecord() {
    out_ << "수정할 직원 ID 입력: ";
    int id;
    in_ >> id;
    in_.ignore();

    auto found = repo_.readById(id);
    if (!found) {
        out_ << "해당 직원을 찾을 수 없습니다.\n";
        return;
    }

    out_ << "--- 현재 정보 ---\n";
    printEmployee(*found);
    out_ << "수정할 필드:  1.이름  2.부서  3.급여\n선택 > ";
    int choice;
    in_ >> choice;
    in_.ignore();

    Employee updated = *found;
    out_ << "새 값 입력: ";
    if (choice == 1) {
        std::getline(in_, updated.name);
    } else if (choice == 2) {
        std::getline(in_, updated.department);
    } else if (choice == 3) {
        in_ >> updated.salary;
        in_.ignore();
    } else {
        out_ << "올바른 선택이 아닙니다.\n";
        return;
    }

    repo_.update(id, updated);
    out_ << "수정되었습니다.\n";
}

// ─── 5. 직원 삭제 (안전한 삭제 — 확인 prompt) ────────────────────────────────

void Menu::deleteRecord() {
    out_ << "삭제할 직원 ID 입력: ";
    int id;
    in_ >> id;
    in_.ignore();

    auto found = repo_.readById(id);
    if (!found) {
        out_ << "해당 직원을 찾을 수 없습니다.\n";
        return;
    }

    out_ << "--- 삭제 대상 ---\n";
    printEmployee(*found);
    out_ << "정말 삭제하시겠습니까? (y/N) > ";
    std::string confirm;
    std::getline(in_, confirm);

    if (confirm == "y" || confirm == "Y") {
        repo_.remove(id);
        out_ << "삭제되었습니다.\n";
    } else {
        out_ << "삭제가 취소되었습니다.\n";
    }
}
