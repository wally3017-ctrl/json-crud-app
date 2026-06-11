#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <sstream>
#include "MockJsonStorage.h"
#include "MockRepository.h"
#include "../src/Menu.h"

using ::testing::Return;
using ::testing::_;

class MenuTest : public ::testing::Test {
protected:
    MockJsonStorage dummyStorage;           // MockRepository 생성자에 필요한 더미
    MockRepository  mockRepo{ dummyStorage };
};

// 전체 목록 조회 — readAll() 1회 호출 확인
TEST_F(MenuTest, ShowListCallsReadAll) {
    EXPECT_CALL(mockRepo, readAll())
        .WillOnce(Return(std::vector<Employee>{}));

    std::istringstream in("1\n0\n");
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();

    EXPECT_NE(out.str().find("등록된 직원이 없습니다"), std::string::npos);
}

// 직원 추가 — create() 1회 호출 확인
TEST_F(MenuTest, AddRecordCallsCreate) {
    EXPECT_CALL(mockRepo, create(_)).Times(1);

    std::istringstream in("3\n김영희\n마케팅팀\n3500000\n0\n");
    std::ostringstream out;
    Menu menu(mockRepo, in, out);
    menu.run();

    EXPECT_NE(out.str().find("등록되었습니다"), std::string::npos);
}

// 삭제 취소 — y 외 입력 시 remove() 미호출 확인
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
