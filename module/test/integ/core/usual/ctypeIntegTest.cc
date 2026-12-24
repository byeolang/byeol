#include "core/builtin/ctype.hpp"
#include "test/byeolIntegTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct ctypeIntegTest: public byeolIntegTest {
        /** @return what @p expr is as a string, or the message of the last error. */
        std::string eval(const std::string& expr) {
            std::string src =
                "foo() str\n    ret (" + expr + ") as str\nmain() int\n    out = foo()\n    0\nout := \"none\"\n";
            _src = src;
            make().parse(_src.c_str()).shouldVerified(true);
            run();
            if(getReport()) return (*getReport().last())->getMsg();
            const nStr* out = getSubPod()->sub<nStr>("out");
            return out ? out->get() : "<null>";
        }

        nbool isVerified(const std::string& expr) {
            _src = "main() int\n    it := " + expr + "\n    0\n";
            make().negative().parse(_src.c_str());
            return !getReport();
        }

        void expectErr(const std::string& expr, errCode code) {
            eval(expr);
            EXPECT_TRUE(getReport().inErr(code)) << expr;
        }

    private:
        std::string _src;
    };
} // namespace

TEST_F(ctypeIntegTest, int64Arithmetic) {
    ASSERT_EQ(eval("(\"3000000000\" as ctype.int64) * 3"), "9000000000");
    ASSERT_EQ(eval("1 - (5 as ctype.int64)"), "-4");
    ASSERT_EQ(eval("17 / (5 as ctype.int64)"), "3");
    ASSERT_EQ(eval("17 % (5 as ctype.int64)"), "2");
    ASSERT_EQ(eval("(1 as ctype.int64) << 40"), "1099511627776");
}

TEST_F(ctypeIntegTest, int64EdgeDoesntTrap) {
    ASSERT_EQ(eval("(\"-9223372036854775808\" as ctype.int64) / -1"), "-9223372036854775808");
    ASSERT_EQ(eval("(\"-9223372036854775808\" as ctype.int64) % -1"), "0");
    expectErr("(3 as ctype.int64) / 0", DIVIDED_BY_ZERO);
    expectErr("(3 as ctype.uint64) % 0", DIVIDED_BY_ZERO);
    expectErr("(3 as ctype.int64) << 64", WRONG_SHIFT);
    expectErr("(3 as ctype.int64) >> -1", WRONG_SHIFT);
}

TEST_F(ctypeIntegTest, tooBigLiteralNegative) {
    for(const nchar* src: {"main() int: 2147483648", "main() int: 0x80000000", "main() int: 99999999999999999999"}) {
        make().negative().parse(src).shouldParsed(false);
        ASSERT_TRUE(getReport().inErr(INT_LITERAL_TOO_BIG));
    }
    make().parse("main() int: 2147483647").shouldVerified(true);
}

TEST_F(ctypeIntegTest, uint64) {
    ASSERT_EQ(eval("\"0xFFFFFFFFFFFFFFFF\" as ctype.uint64"), "18446744073709551615");
    ASSERT_EQ(eval("(\"18446744073709551615\" as ctype.uint64) / 2"), "9223372036854775807");
}

TEST_F(ctypeIntegTest, float64KeepsPrecision) {
    ASSERT_EQ(eval("\"0.1\" as ctype.float64"), "0.1");
    ASSERT_EQ(eval("(\"0.1\" as ctype.float64) + (\"0.2\" as ctype.float64)"), "0.30000000000000004");
    ASSERT_EQ(eval("(1 as ctype.float64) / 4"), "0.25");
    ASSERT_EQ(eval("1.5 + (1 as ctype.float64)"), "2.5");
}

TEST_F(ctypeIntegTest, compareWithPrimitiveOnBothSides) {
    ASSERT_EQ(eval("(5 as ctype.int64) == 5"), "true");
    ASSERT_EQ(eval("5 == (5 as ctype.int64)"), "true");
    ASSERT_EQ(eval("5 != (5 as ctype.int64)"), "false");
    ASSERT_EQ(eval("4 < (5 as ctype.int64)"), "true");
    ASSERT_EQ(eval("4 > (5 as ctype.int64)"), "false");
    ASSERT_EQ(eval("5 >= (5 as ctype.int64)"), "true");
    ASSERT_EQ(eval("6 <= (5 as ctype.int64)"), "false");
    ASSERT_EQ(eval("1.5 < (2 as ctype.float64)"), "true");
}

TEST_F(ctypeIntegTest, narrowingIsExplicitAndChecked) {
    ASSERT_EQ(eval("(7 as ctype.int64) as int"), "7");
    expectErr("(\"3000000000\" as ctype.int64) as int", NUM_OUT_OF_RANGE);
    expectErr("(-1 as ctype.int64) as ctype.uint64", NUM_OUT_OF_RANGE);
    expectErr("-1 as ctype.uint64", NUM_OUT_OF_RANGE);
    expectErr("(\"1e300\" as ctype.float64) as ctype.int64", NUM_OUT_OF_RANGE);
    expectErr("(300 as ctype.int64) as byte", NUM_OUT_OF_RANGE);
}

TEST_F(ctypeIntegTest, wrongStrNegative) {
    expectErr("\"12ab\" as ctype.int64", NOT_A_NUM);
    expectErr("\"\" as ctype.int64", NOT_A_NUM);
    expectErr("\"-1\" as ctype.uint64", NOT_A_NUM);
    expectErr("\"99999999999999999999\" as ctype.int64", NOT_A_NUM);
}

TEST_F(ctypeIntegTest, implicitNarrowingNegative) {
    make()
        .negative()
        .parse(R"SRC(
        foo(n int) int: n
        main() int: foo(5 as ctype.int64)
    )SRC")
        .shouldVerified(false);
    ASSERT_FALSE(isVerified("(1 as ctype.int64) + (1 as ctype.uint64)"));
    ASSERT_FALSE(isVerified("(1 as ctype.int64) + (1 as ctype.float64)"));
}

TEST_F(ctypeIntegTest, implicitWidening) {
    make()
        .parse(R"SRC(
        def holder
            size ctype.uint64
        foo(n ctype.int64, f ctype.float64) ctype.int64
            ret n * 2
        main() int
            h := holder()
            h.size = 30
            sum := foo(4, 1.5)
            sum = sum + 1
            ret (sum + (h.size as ctype.int64)) as int
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 39);
}

TEST_F(ctypeIntegTest, ptr) {
    ASSERT_EQ(eval("ctype.ptr().isNul()"), "true");
    ASSERT_EQ(eval("ctype.ptr(16).isNul()"), "false");
    ASSERT_EQ(eval("ctype.ptr(-1).getAddr()"), "-1");
    expectErr("ctype.ptr().toStr()", NUL_PTR);
    expectErr("ctype.ptr().getInt(0)", NUL_PTR);
}

TEST_F(ctypeIntegTest, buf) {
    make()
        .parse(R"SRC(
        main() int
            b := ctype.buf(8)
            b[0] = 65 as byte
            b[1] = 66 as byte
            b[4] = 1 as byte
            p := b.getPtr()
            if b.toStr() != "AB": ret 1
            if p.toStr() != "AB": ret 2
            if b.toStr(1) != "A": ret 3
            if p.getInt(1) != 1: ret 4
            if p.getByte(1) != (66 as byte): ret 5
            ret b.len()
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 8);
}

TEST_F(ctypeIntegTest, bufOutOfRangeNegative) {
    expectErr("ctype.buf(3)[3]", OUT_OF_RANGE);
    expectErr("ctype.buf(3)[-1]", OUT_OF_RANGE);
    expectErr("ctype.buf(-1).len()", NEGATIVE_LEN);
    expectErr("ctype.buf(3).toStr(4)", OUT_OF_RANGE);
}

TEST_F(ctypeIntegTest, eachObjHasItsOwnBuf) {
    make()
        .parse(R"SRC(
        def holder
            b := ctype.buf(4)
        main() int
            h1 := holder()
            h2 := holder()
            h1.b[0] = 7 as byte
            ret (h2.b[0] as int) * 10 + (h1.b[0] as int)
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 7);
}

TEST_F(ctypeIntegTest, strOfFloat64) {
    make()
        .parse(R"SRC(
        main() int
            if (10 as ctype.float64) as str != "10": ret 1
            if (1710 as ctype.float64) as str != "1710": ret 2
            if ("0.1" as ctype.float64) as str != "0.1": ret 3
            if ("-1e300" as ctype.float64) as str != "-1e+300": ret 4
            if ("123456.5" as ctype.float64) as str != "123456.5": ret 5
            ret 0
    )SRC")
        .shouldVerified(true);
    str res = run();
    ASSERT_FALSE(getReport());
    ASSERT_EQ(*res->cast<nint>(), 0);
}

TEST_F(ctypeIntegTest, writeThroughPtr) {
    make()
        .parse(R"SRC(
        main() int
            buf := ctype.buf(32)
            p := buf.getPtr()
            p.setInt(1, 7)
            p.setInt64(1, 9 as ctype.int64)
            p.setPtr(2, p)
            if p.getInt(1) != 7: ret 1
            if p.getInt64(1) != 9: ret 2
            if p.getPtr(2).getAddr() != p.getAddr(): ret 3
            if ctype.ptr(255) as str != "0xff": ret 4
            ret 0
    )SRC")
        .shouldVerified(true);
    str res = run();
    ASSERT_FALSE(getReport());
    ASSERT_EQ(*res->cast<nint>(), 0);
}
