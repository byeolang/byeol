#include "test/cBindingTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct cCallbackIntegTest: public cBindingTest {
        const std::string types = R"SRC(
:c("typedef int (*binary)(int a, int b)")
binary(a int, b int) int
:c("typedef int (*onEach)(const char* name, void* data)")
onEach(name str, data ctype.ptr) int

plus(a int, b int) int: a + b
)SRC";
    };
} // namespace

TEST_F(cCallbackIntegTest, funcOfPod) {
    ASSERT_EQ(eval(R"SRC(
    :c("int applyTwice(binary f, int a, int b)")
    apply(f binary, a int, b int) int
)SRC",
                  "lib.apply(plus, 1, 10)", types),
        "21");
}

TEST_F(cCallbackIntegTest, methodKeepsMe) {
    ASSERT_EQ(eval(R"SRC(
    :c("int eachName(int (*f)(const char* name, void* data), void* data)")
    each(f onEach, data ctype.ptr) int
    test() str
        t := tray()
        sum := each(t.put, ctype.ptr(7))
        ret t.names + (sum as str)
)SRC",
                  "lib.test()", types + R"SRC(
def tray
    names := ""
    put(name str, data ctype.ptr) int
        names = names + name
        data.getAddr() as int
)SRC"),
        "abcdef21");
}

TEST_F(cCallbackIntegTest, lambdaCaptures) {
    ASSERT_EQ(eval(R"SRC(
    :c("int applyTwice(binary f, int a, int b)")
    apply(f binary, a int, b int) int
    test() int
        bias := 100
        ret apply((a int, b int) int: a + b + bias, 1, 10)
)SRC",
                  "lib.test()", types),
        "221");
}

TEST_F(cCallbackIntegTest, storedByC) {
    ASSERT_EQ(eval(R"SRC(
    :c("void storeBinary(binary f)")
    store(f binary) void
    :c("int callStored(int a, int b)")
    call(a int, b int) int
    test() int
        store(plus)
        ret call(3, 4)
)SRC",
                  "lib.test()", types),
        "7");
}

TEST_F(cCallbackIntegTest, typeItselfIsNul) {
    ASSERT_EQ(eval(R"SRC(
    :c("void storeBinary(binary f)")
    store(f binary) void
    :c("int callStored(int a, int b)")
    call(a int, b int) int
    test() int
        store(binary)
        ret call(3, 4)
)SRC",
                  "lib.test()", types),
        "-1");
}

TEST_F(cCallbackIntegTest, callbackCallsC) {
    ASSERT_EQ(eval(R"SRC(
    :c("int applyTwice(binary f, int a, int b)")
    apply(f binary, a int, b int) int
    :c("int addInt(int a, int b)")
    add(a int, b int) int
    again(a int, b int) int: apply(plus, add(a, b), b)
    test() int: apply(again, 1, 1)
)SRC",
                  "lib.test()", types),
        "7");
}

TEST_F(cCallbackIntegTest, structToCallback) {
    ASSERT_EQ(eval(R"SRC(
    :c("int visitVec(int (*f)(const vec* it))")
    visit(f onVec) int
)SRC",
                  "lib.visit(sumOf)", R"SRC(
:c("typedef struct { int x; int y; } vec")
def vec
    x int
    y int
:c("typedef int (*onVec)(const vec*)")
onVec(it vec) int
sumOf(it vec) int: it.x + it.y
)SRC"),
        "34");
}

TEST_F(cCallbackIntegTest, fieldOfStruct) {
    ASSERT_EQ(eval(R"SRC(
    :c("int runHooks(const hooks* it)")
    run(it hooks) int
    test() int
        h := hooks()
        h.base = 41
        if run(h) != 40: ret 1
        h.onAdd = plus
        ret run(h)
)SRC",
                  "lib.test()", types + R"SRC(
minus(a int, b int) int: a - b
:c("typedef struct { int base; int (*onAdd)(int, int); } hooks")
def hooks
    base int
    onAdd := minus
)SRC"),
        "42");
}

TEST_F(cCallbackIntegTest, errInCallbackNegative) {
    expectErr(R"SRC(
    :c("int applyTwice(int (*f)(int, int), int a, int b)")
    apply(f binary, a int, b int) int
    broken(a int, b int) int: ((a as ctype.int64) / 0) as int
    binary(a int, b int) int
    test() int: apply(broken, 1, 10)
)SRC",
        "lib.test()", DIVIDED_BY_ZERO);
}

TEST_F(cCallbackIntegTest, signatureNegative) {
    expectWrong(R"SRC(
    :c("int applyTwice(int (*f)(int, int), int a, int b)")
    apply(f onStr, a int, b int) int
)SRC",
        C_PARAM_NOT_MATCH, "'b' is 'str'", "onStr(a int, b str) int\n");
    expectWrong(R"SRC(
    :c("int applyTwice(int (*f)(int, int), int a, int b)")
    apply(f onOne, a int, b int) int
)SRC",
        C_PARAM_LEN_NOT_MATCH, "onOne", "onOne(a int) int\n");
    expectWrong(R"SRC(
    :c("int applyTwice(int (*f)(int, int), int a, int b)")
    apply(f wrong, a int, b int) int
)SRC",
        C_CALLBACK_NOT_MATCH, "wrong", ":c(\"typedef void (*wrong)(int, int)\")\nwrong(a int, b int) void\n");
}

TEST_F(cCallbackIntegTest, returnsStr) {
    ASSERT_EQ(eval(R"SRC(
    :c("int lenOfName(const char* (*f)(int))")
    lenOf(f makeName) int
)SRC",
                  "lib.lenOf(makeName)", R"SRC(
makeName(n int) str: "it is long enough to be on the heap: " + (n as str)
)SRC"),
        "38");
}

TEST_F(cCallbackIntegTest, returnsVoid) {
    ASSERT_EQ(eval(R"SRC(
    :c("int runVoid(void (*f)(void* data), void* data)")
    run(f onRun, data ctype.ptr) int
    test() int
        t := tray()
        run(t.count, ctype.ptr(5))
        ret t.sum
)SRC",
                  "lib.test()", R"SRC(
onRun(data ctype.ptr) void
def tray
    sum := 0
    count(data ctype.ptr) void: sum += data.getAddr() as int
)SRC"),
        "10");
}

TEST_F(cCallbackIntegTest, funcOfC) {
    ASSERT_EQ(eval(R"SRC(
    :c("int applyTwice(binary f, int a, int b)")
    apply(f binary, a int, b int) int
    :c("int addInt(int a, int b)")
    add(a int, b int) int
)SRC",
                  "lib.apply(lib.add, 1, 10)", types),
        "21");
}

TEST_F(cCallbackIntegTest, variadicTakesWhatIsBound) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef struct counterHandle counterHandle")
    def counter: ;
    :c("int variadicCall(int count, ...)")
    call(count int, f binary, v vec, handle counter) int
    test() int
        v := vec()
        v.x = 3
        v.y = 4
        ret call(3, plus, v, counter())
)SRC",
                  "lib.test()", types + R"SRC(
:c("typedef struct { int x; int y; } vec")
def vec
    x int
    y int
)SRC"),
        "700");
}

TEST_F(cCallbackIntegTest, methodInVariable) {
    ASSERT_EQ(eval(R"SRC(
    :c("int applyTwice(binary f, int a, int b)")
    apply(f binary, a int, b int) int
    test() int
        b := biased()
        b.bias = 100
        f := b.add
        ret apply(f, 1, 10) + f(1, 1)
)SRC",
                  "lib.test()", types + R"SRC(
def biased
    bias := 0
    add(a int, b int) int: a + b + bias
)SRC"),
        "323");
}

TEST_F(cCallbackIntegTest, funcOfCInVariable) {
    ASSERT_EQ(eval(R"SRC(
    :c("int addInt(int a, int b)")
    add(a int, b int) int
    :c("int applyTwice(binary f, int a, int b)")
    apply(f binary, a int, b int) int
    get() binary: lib.add
    test() str
        f := lib.add
        ret (f(1, 2) as str) + " " + (apply(f, 1, 10) as str) + " " + (apply(get(), 1, 10) as str)
)SRC",
                  "lib.test()", types),
        "3 21 21");
}

TEST_F(cCallbackIntegTest, arrChangesItsLength) {
    ASSERT_EQ(eval(R"SRC(
    :c("void visitInts(int* it, int len, void (*f)(int n))")
    visit(it int[], len int, f onInt) void
    test() str
        visit(nums, 2, grow)
        ret (nums.len() as str) + " " + (nums[0] as str) + (nums[1] as str) + (nums[2] as str)
    grow(n int) void
        nums.add(7)
        nums.add(7)
)SRC",
                  "lib.test()", R"SRC(
nums := {1, 2}
onInt(n int) void
)SRC"),
        "6 237");
}

TEST_F(cCallbackIntegTest, funcOfElemAndCallResult) {
    ASSERT_EQ(eval(R"SRC(
    :c("int applyTwice(binary f, int a, int b)")
    apply(f binary, a int, b int) int
    test() str
        boxes := {box(), box()}
        boxes[1].f = minus
        f := boxes[1].f
        g := make().f
        ret (apply(f, 9, 1) as str) + (apply(g, 9, 1) as str) + (apply(boxes[1].f, 9, 1) as str) + (apply(make().f, 9, 1) as str)
)SRC",
                  "lib.test()", types + R"SRC(
minus(a int, b int) int: a - b
def box
    f := plus
make() box
    ret1 := box()
    ret1.f = minus
    ret ret1
)SRC"),
        "7777");
}

TEST_F(cCallbackIntegTest, emptyFunc) {
    ASSERT_EQ(eval(R"SRC(
    :c("void visitInts(int* it, int len, void (*f)(int n))")
    visit(it int[], len int, f onInt) void
    test() str
        visit({1, 2}, 2, nothing)
        ret "ok"
    nothing(n int) void: ;
)SRC",
                  "lib.test()", R"SRC(
onInt(n int) void
)SRC"),
        "ok");
}
