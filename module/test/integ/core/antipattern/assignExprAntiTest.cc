#include "test/byeolIntegTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct assignExprAntiTest: public byeolIntegTest {};
}

// assigning is a statement. these used to pass only because the right side was a block.
TEST_F(assignExprAntiTest, assignAsArgumentNegative) {
    make()
        .negative()
        .parse(R"SRC(
        foo(n int) int: n
        main() void
            a := 0
            foo(a = if true
                5
            else
                6
            )
    )SRC")
        .shouldParsed(false);
}

TEST_F(assignExprAntiTest, assignAsSecondArgumentNegative) {
    make()
        .negative()
        .parse(R"SRC(
        foo(x int, n int) int: n
        main() void
            a := 0
            foo(1, a = if true
                5
            else
                6
            )
    )SRC")
        .shouldParsed(false);
}

TEST_F(assignExprAntiTest, assignInParenthesesNegative) {
    make()
        .negative()
        .parse(R"SRC(
        main() void
            a := 0
            b := (a = if true
                5
            else
                6
            )
    )SRC")
        .shouldParsed(false);
}

TEST_F(assignExprAntiTest, assignAsArrayElementNegative) {
    make()
        .negative()
        .parse(R"SRC(
        main() void
            a := 0
            b := {a = if true
                5
            else
                6
            }
    )SRC")
        .shouldParsed(false);
}

TEST_F(assignExprAntiTest, assignAsInitialValueNegative) {
    make()
        .negative()
        .parse(R"SRC(
        main() void
            a := 0
            b := a = if true
                5
            else
                6
    )SRC")
        .shouldParsed(false);
}

TEST_F(assignExprAntiTest, assignAsReturnValueNegative) {
    make()
        .negative()
        .parse(R"SRC(
        main() void
            a := 0
            ret a = if true
                5
            else
                6
    )SRC")
        .shouldParsed(false);
}
