#include "test/byeolIntegTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct dottedTypeIntegTest: public byeolIntegTest {};
}

TEST_F(dottedTypeIntegTest, returnType) {
    make()
        .parse(R"SRC(
        def a
            def b
                age := 11
        foo() a.b
            ret a.b()
        main() int
            foo().age
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 11);
}

TEST_F(dottedTypeIntegTest, paramAndArray) {
    make()
        .parse(R"SRC(
        def a
            def b
                age := 11
        sum(it a.b, others a.b[]) int
            it.age + others[0].age + others.len()
        main() int
            sum(a.b(), {a.b()})
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 23);
}

TEST_F(dottedTypeIntegTest, asAndIs) {
    make()
        .parse(R"SRC(
        def a
            def b
                age := 11
        main() int
            it := a.b()
            if it is a.b
                ret (it as a.b).age
            ret 0
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 11);
}

TEST_F(dottedTypeIntegTest, unknownTypeNegative) {
    make()
        .negative()
        .parse(R"SRC(
        def a
            age := 1
        foo() a.b
            ret a.b()
        main() int: 1
    )SRC")
        .shouldVerified(false);
}
