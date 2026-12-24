#include "test/cBindingTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct cHandleIntegTest: public cBindingTest {
        const std::string decls = R"SRC(
    :c("typedef struct counterHandle counterHandle")
    def counter: ;

    :c("int openCounter(int from, counterHandle** out)")
    open(from int, out counter) int
    :c("counterHandle* makeCounter(int from)")
    make(from int) counter
    :c("int nextCounter(counterHandle* it)")
    count(it counter) int
    :c("void closeCounter(struct counterHandle** it)")
    close(it counter) void
    :c("int isNulCounter(const counterHandle* it)")
    check(it counter) int
    :c("void* echoPtr(void* it)")
    echo(it counter) ctype.ptr

    testOpen() int
        it := counter()
        if !it.isNul(): ret 1
        if open(5, it) != 0: ret 2
        if it.isNul(): ret 3
        if count(it) != 6: ret 4
        same := it
        if count(same) != 7: ret 5
        close(it)
        if !it.isNul(): ret 6
        ret 0
    testMake() int
        it := make(1)
        empty := make(-1)
        if it.isNul(): ret 1
        if !empty.isNul(): ret 2
        if check(empty) != 1: ret 3
        if check(it) != 0: ret 4
        if echo(it).getAddr() != it.getPtr().getAddr(): ret 5
        res := count(it)
        close(it)
        ret res * 10
)SRC";
    };
} // namespace

TEST_F(cHandleIntegTest, outParam) { ASSERT_EQ(eval(decls, "lib.testOpen()"), "0"); }

TEST_F(cHandleIntegTest, returned) { ASSERT_EQ(eval(decls, "lib.testMake()"), "20"); }

TEST_F(cHandleIntegTest, pointerTypedef) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef struct counterHandle* COUNTER")
    def counter: ;
    :c("COUNTER makeCounter(int from)")
    make(from int) counter
    :c("int nextCounter(COUNTER it)")
    count(it counter) int
)SRC",
                  "lib.count(lib.make(3))"),
        "4");
}

TEST_F(cHandleIntegTest, otherHandleNegative) {
    expectWrong(R"SRC(
    :c("typedef struct counterHandle counterHandle")
    def counter: ;
    :c("typedef struct other other")
    def other: ;
    :c("int nextCounter(counterHandle* it)")
    count(it other) int
)SRC",
        C_PARAM_NOT_MATCH, "'it'");
}

TEST_F(cHandleIntegTest, typedefOfVoid) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef void COUNTER")
    def counter: ;
    :c("COUNTER* makeCounter(int from)")
    open(from int) counter
    :c("int nextCounter(COUNTER* it)")
    step(it counter) int
    :c("void* echoPtr(void* it)")
    echo(it counter) ctype.ptr
    test() int
        c := open(4)
        d := counter()
        d.setPtr(echo(c))
        step(c)
        ret step(d)
)SRC",
                  "lib.test()"),
        "6");
}
