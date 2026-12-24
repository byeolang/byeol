#include "test/byeolIntegTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct annotationIntegTest: public byeolIntegTest {
        void SetUp() override {
            byeolIntegTest::SetUp();
            logs.clear();
        }

        static inline std::vector<std::string> logs;
    };

    // records what it has been attached to.
    class markAnnotation: public annotation {
        BY(CLASS(markAnnotation, annotation))

    public:
        const std::string& getName() const override {
            static std::string inner = "mark";
            return inner;
        }

        node* annotate(node& def, errReport& rpt) const override {
            const defVarExpr* var = def.cast<defVarExpr>();
            std::string log = var ? var->getName() : def.getSrc().getName();
            for(const node& e: getArgs())
                log += "," + e.as<nStr>()->get();
            annotationIntegTest::logs.push_back(log);
            return &def;
        }
    };

    // swaps the definition with a func returning 77.
    class swapAnnotation: public annotation {
        BY(CLASS(swapAnnotation, annotation))

    public:
        const std::string& getName() const override {
            static std::string inner = "swap";
            return inner;
        }

        node* annotate(node& def, errReport& rpt) const override {
            func& cast = def.cast<func>() OR.ret(nullptr);
            blockExpr& blk = *new blockExpr();
            blk.getStmts().add(new nInt(77));
            func* ret = new func(cast.getModifier(), (const funcType&) cast.getType(), blk);
            coreInternal::setSrc(*ret, cast.getSrc());
            return ret;
        }
    };
} // namespace

TEST_F(annotationIntegTest, attachToFunc) {
    make()
        .parse(R"SRC(
        :mark("hello")
        foo() int
            ret 3
        main() int
            foo()
    )SRC")
        .shouldVerified(true);

    ASSERT_EQ(logs, std::vector<std::string>({"foo,hello"}));
    str res = run();
    ASSERT_TRUE(res);
    ASSERT_EQ(*res->cast<nint>(), 3);
}

TEST_F(annotationIntegTest, attachWithoutArgs) {
    make()
        .parse(R"SRC(
        :mark
        foo() int: 3
        :mark()
        boo() int: 4
        main() int: foo() + boo()
    )SRC")
        .shouldVerified(true);

    ASSERT_EQ(logs, std::vector<std::string>({"foo", "boo"}));
    ASSERT_EQ(*run()->cast<nint>(), 7);
}

TEST_F(annotationIntegTest, attachToObjAndItsFunc) {
    make()
        .parse(R"SRC(
        :mark("outer")
        def lib
            age := 22
            :mark("inner")
            foo() int
                age

            :mark("empty")
            def db: ;

        main() int
            lib.foo()
    )SRC")
        .shouldVerified(true);

    // the children are complete before their owner.
    ASSERT_EQ(logs, std::vector<std::string>({"foo,inner", "db,empty", "lib,outer"}));
    ASSERT_EQ(*run()->cast<nint>(), 22);
}

TEST_F(annotationIntegTest, stackedOnesAreAppliedFromTheTop) {
    make()
        .parse(R"SRC(
        :mark("1")

        # comments and blank lines are fine between them.
        :mark("2", 3, 2.5, true)

        foo() int: 1
        main() int: foo()
    )SRC")
        .shouldVerified(true);

    ASSERT_EQ(logs.size(), 2);
    ASSERT_EQ(logs[0], "foo,1");
    ASSERT_EQ(logs[1].substr(0, 7), "foo,2,3");
}

TEST_F(annotationIntegTest, multilineArgs) {
    make()
        .parse(R"SRC(
        :mark("a",
              "b
c")
        foo() int: 1
        main() int: foo()
    )SRC")
        .shouldVerified(true);

    ASSERT_EQ(logs, std::vector<std::string>({"foo,a,b\nc"}));
}

TEST_F(annotationIntegTest, attachToAbstractFuncAndProperty) {
    make()
        .parse(R"SRC(
        :mark
        foo(a int) int
        :mark
        age := 3
        main() int: age
    )SRC")
        .shouldParsed(true);

    ASSERT_EQ(logs, std::vector<std::string>({"foo", "age"}));
}

TEST_F(annotationIntegTest, attachInsideOfFunc) {
    make()
        .parse(R"SRC(
        main() int
            :mark
            age := 3
            if age > 2
                age = 4
            age
    )SRC")
        .shouldVerified(true);

    ASSERT_EQ(logs, std::vector<std::string>({"age"}));
    ASSERT_EQ(*run()->cast<nint>(), 4);
}

TEST_F(annotationIntegTest, inlineBlocksStillWork) {
    make()
        .parse(R"SRC(
        def a: foo() int: 3
        :mark
        def b: foo() int: 4
        main() int
            sum := 0
            for n in 0..3: sum = sum + n
            if sum > 100: ret 1
            sum + a.foo() + b.foo()
    )SRC")
        .shouldVerified(true);

    ASSERT_EQ(logs, std::vector<std::string>({"b"}));
    ASSERT_EQ(*run()->cast<nint>(), 10);
}

TEST_F(annotationIntegTest, replaceTheDefinition) {
    make()
        .parse(R"SRC(
        :swap
        foo() int: 1
        main() int: foo()
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 77);
}

TEST_F(annotationIntegTest, unknownNameNegative) {
    make()
        .negative()
        .parse(R"SRC(
        :nope("a")
        foo() int: 1
        main() int: foo()
    )SRC")
        .shouldParsed(false);

    ASSERT_TRUE(getReport().inErr(ANNOTATION_NOT_EXIST));
    const nerr& e = getReport().get(0) TO(template cast<nerr>()) OR_ASSERT(e);
    ASSERT_EQ(e.getPos().row, 2);
}

TEST_F(annotationIntegTest, everyUnknownNameIsReportedNegative) {
    make()
        .negative()
        .parse(R"SRC(
        :nope
        :nope2
        foo() int: 1
        main() int: foo()
    )SRC")
        .shouldParsed(false);
    ASSERT_EQ(getReport().len(), 2);
}

TEST_F(annotationIntegTest, argShouldBeLiteralNegative) {
    make()
        .negative()
        .parse(R"SRC(
        name := "a"
        :mark(name)
        foo() int: 1
        main() int: foo()
    )SRC")
        .shouldParsed(false);
    ASSERT_TRUE(getReport().inErr(ANNOTATION_ARG_NOT_LITERAL));
}

TEST_F(annotationIntegTest, nothingToAttachNegative) {
    make()
        .negative()
        .parse(R"SRC(
        main() int: 1
        :mark
    )SRC")
        .shouldParsed(false);
    ASSERT_TRUE(getReport().inErr(SYNTAX_ERR));
}

TEST_F(annotationIntegTest, attachToExprNegative) {
    make()
        .negative()
        .parse(R"SRC(
        main() int
            :mark
            1 + 2
    )SRC")
        .shouldParsed(false);
    ASSERT_TRUE(getReport().inErr(SYNTAX_ERR));
}

TEST_F(annotationIntegTest, onTheSameLineNegative) {
    make()
        .negative()
        .parse(R"SRC(
        :mark foo() int: 1
        main() int: foo()
    )SRC")
        .shouldParsed(false);
    ASSERT_TRUE(getReport().inErr(SYNTAX_ERR));
}

TEST_F(annotationIntegTest, insideOfInlineBlockNegative) {
    make()
        .negative()
        .parse(R"SRC(
        def a: :mark foo() int: 1
        main() int: a.foo()
    )SRC")
        .shouldParsed(false);
    ASSERT_TRUE(getReport().inErr(SYNTAX_ERR));
}
