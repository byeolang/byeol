#include "test/byeolIntegTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct assignExprIntegTest: public byeolIntegTest {};
}

TEST_F(assignExprIntegTest, simpleAssign) {
    if(make()
            .parse(R"SRC(
        age int
        main() int
            age = 5 # ret age implicitly
    )SRC")
            .shouldVerified(true)) {
        run();
        node& res = getSubPod() OR_ASSERT(res);

        const nInt& o = res.sub<nInt>("age") OR_ASSERT(o);
        ASSERT_EQ(*o.cast<nint>(), 5);
    }
}

TEST_F(assignExprIntegTest, simpleAssign1) {
    make()
        .parse(R"SRC(
        main() int
            ans := ""
            ans += "l"
            ans == "l"
    )SRC")
        .shouldVerified(true);

    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res.cast<nint>(), 1);
}

TEST_F(assignExprIntegTest, simpleAssign2) {
    make()
        .parse(R"SRC(
        main() int
            ans := "0"
            ans += "l"
            ret ans == "0l"
    )SRC")
        .shouldVerified(true);
}

TEST_F(assignExprIntegTest, simpleAssignReturn) {
    make()
        .parse(R"SRC(
        age int
        main() void
            age = 5
    )SRC")
        .shouldVerified(true);
}

TEST_F(assignExprIntegTest, assignLocalVariable) {
    if(make()
            .parse(R"SRC(
        age int
        main() int
            age = 5

            age int
            age = 3
            ret age
    )SRC")
            .shouldVerified(true)) {
        run();
        node& res = getSubPod() OR_ASSERT(res);

        const nInt& o = res.sub<nInt>("age") OR_ASSERT(o);
        ASSERT_EQ(*o.cast<int>(), 5);
    }
}

TEST_F(assignExprIntegTest, assignTypeNegative) {
    make()
        .negative()
        .parse(R"SRC(
        age int
        main() int
            ret age = "wow"
    )SRC")
        .shouldParsed(false);
}

TEST_F(assignExprIntegTest, mysteriousDeath) {
    make()
        .parse(R"SRC(
        age := 0
        main() int
            age = age + 1 # assignment is not expression but it can be returned.
    )SRC")
        .shouldVerified(true);
    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res.cast<int>(), 1);
}

TEST_F(assignExprIntegTest, assignClassNegative) {
    make()
        .negative()
        .parse(R"SRC(
        def A
            foo() void
                ret

        main() void
            a A
            a = 5
    )SRC")
        .shouldParsed(true);
    shouldVerified(false);
}

TEST_F(assignExprIntegTest, assignClassNegative2) {
    make()
        .negative()
        .parse(R"SRC(
        def A
            foo() void
                ret

        main() void
            a := 25
            b A
            a = b
    )SRC")
        .shouldParsed(true);
    shouldVerified(false);
}

TEST_F(assignExprIntegTest, assignAssignedValueNegative) {
    make()
        .negative()
        .parse(R"SRC(
        main() int
            a1 int
            a1 = a2 := 55
            ret a1
    )SRC")
        .shouldParsed(false);
}

TEST_F(assignExprIntegTest, assignAssignedValue) {
    make()
        .parse(R"SRC(
        main() int
            a1 int
            a2 := 55
            a1 = a2
            ret a1
    )SRC")
        .shouldVerified(true);

    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res.cast<nint>(), 55);
}

TEST_F(assignExprIntegTest, assignAssignedValue2) {
    make()
        .parse(R"SRC(
        main() int
            a1 int
            a2 int
            a2 = 55
            a1 = a2
            ret a1
    )SRC")
        .shouldVerified(true);

    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res.cast<nint>(), 55);
}

TEST_F(assignExprIntegTest, assignForExprDeclaringLocalVariable) {
    make()
        .parse(R"SRC(
        main() int
            abc int[]
            abc = for n in 0..5
                x := n + 1
                x * 2
            abc[3] # abc = {2, 4, 6, 8, 10}
    )SRC")
        .shouldVerified(true);

    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res->cast<nint>(), 8);
}

TEST_F(assignExprIntegTest, chainedAssignOfIfExpr) {
    make()
        .parse(R"SRC(
        main() int
            a := 0
            b := 0
            b = a = if true
                5
            else
                6
            a + b
    )SRC")
        .shouldVerified(true);

    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res.cast<nint>(), 10);
}

TEST_F(assignExprIntegTest, assignOfIfExprAfterColon) {
    make()
        .parse(R"SRC(
        main() int
            a := 0
            if true: a = if true
                    5
                else
                    6
            a
    )SRC")
        .shouldVerified(true);

    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res.cast<nint>(), 5);
}

TEST_F(assignExprIntegTest, ifExprAsArgument) {
    make()
        .parse(R"SRC(
        foo(n int) int: n
        main() int
            foo(if true
                5
            else
                6
            )
    )SRC")
        .shouldVerified(true);

    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res.cast<nint>(), 5);
}

TEST_F(assignExprIntegTest, assignConstNegative) {
    make()
        .negative()
        .parse(R"SRC(
        def person
            AGE := 33
            foo() void
                AGE = 22
                ret AGE
        main() int
            person.foo()
    )SRC")
        .shouldVerified(false);
}

// TODO: assignNegative inheritence
// TODO: assignDotChain: A.B.name
// TODO: assignComplexDotChain: B[A.foo() + 3].name

TEST_F(assignExprIntegTest, variableKeepsItsType) {
    make()
        .parse(R"SRC(
        def holder
            rate flt
        main() int
            h := holder()
            h.rate = 3
            local := 1.0
            local = 5
            ret ((h.rate / 2 + local / 2) * 10) as int
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 40);
}

TEST_F(assignExprIntegTest, methodRemembersItsObj) {
    make()
        .parse(R"SRC(
        plain(n int) int: n
        def adder
            base := 0
            add(n int) int: base + n
        def holder
            on := plain
        main() int
            a := adder()
            a.base = 30
            h := holder()
            h.on = a.add
            ret h.on(4)
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 34);
}
