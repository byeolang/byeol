#include "test/cBindingTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct cFuncIntegTest: public cBindingTest {};
} // namespace

TEST_F(cFuncIntegTest, callSystemLibrary) {
    make()
        .parse(R"SRC(
        :clib("c")
        def libc
            :c("int abs(int n);")
            abs(n int) int
        main() int: libc.abs(-7)
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 7);
}

TEST_F(cFuncIntegTest, numbers) {
    const std::string decls = R"SRC(
    :c("int addInt(int a, int b)")
    add(a int, b int) int
    :c("signed char negSchar(signed char a)")
    neg(a int) int
    :c("unsigned char nextUchar(unsigned char)")
    nextUchar(a byte) byte
    :c("char nextChar(char)")
    nextChar(a byte) byte
    :c("unsigned short nextUshort(unsigned short)")
    nextUshort(a int) int
    :c("unsigned int maxUint(void)")
    maxUint() ctype.int64
    :c("long long mulLonglong(long long, long long)")
    mul(a ctype.int64, b ctype.int64) ctype.int64
    :c("uint64_t maxUlonglong()")
    maxUlonglong() ctype.uint64
    :c("float halfFlt(float)")
    half(a flt) flt
    :c("double sumDouble(double a, float b, int c)")
    sum(a ctype.float64, b flt, c int) ctype.float64
    :c("bool notBool(bool)")
    not1(a bool) bool
    :c("double sumMany(int a, double b, long long c, float d, int e, double f, int g, int h, int i, int j, double k)")
    many(a int, b ctype.float64, c ctype.int64, d flt, e int, f ctype.float64, g int, h int, i int, j int, k flt) ctype.float64
)SRC";
    ASSERT_EQ(eval(decls, "lib.add(3, 4)"), "7");
    ASSERT_EQ(eval(decls, "lib.neg(127)"), "-127");
    ASSERT_EQ(eval(decls, "lib.nextUchar(254 as byte) as int"), "255");
    ASSERT_EQ(eval(decls, "lib.nextChar(200 as byte) as int"), "201");
    ASSERT_EQ(eval(decls, "lib.nextUshort(65534)"), "65535");
    ASSERT_EQ(eval(decls, "lib.maxUint()"), "4294967295");
    ASSERT_EQ(eval(decls, "lib.mul(\"3000000000\" as ctype.int64, 3)"), "9000000000");
    ASSERT_EQ(eval(decls, "lib.maxUlonglong()"), "18446744073709551615");
    ASSERT_EQ(eval(decls, "lib.half(5.0)"), eval(decls, "2.5"));
    ASSERT_EQ(eval(decls, "lib.sum(\"0.1\" as ctype.float64, 0.5, 2)"), "2.6");
    ASSERT_EQ(eval(decls, "lib.not1(true)"), "false");
    ASSERT_EQ(eval(decls, "lib.many(1, 2, 3, 4.0, 5, 6, 7, 8, 9, 10, 11.5)"), "66.5");
}

TEST_F(cFuncIntegTest, argOutOfRangeNegative) {
    const std::string decls = R"SRC(
    :c("signed char negSchar(signed char a)")
    neg(a int) int
    :c("unsigned short nextUshort(unsigned short)")
    nextUshort(a int) int
)SRC";
    expectErr(decls, "lib.neg(128)", NUM_OUT_OF_RANGE);
    expectErr(decls, "lib.nextUshort(-1)", NUM_OUT_OF_RANGE);
}

TEST_F(cFuncIntegTest, voidAndState) {
    const std::string decls = R"SRC(
    :c("void increase()")
    increase() void
    :c("int getCounter()")
    get() int
    test() int
        before := get()
        increase()
        increase()
        ret get() - before
)SRC";
    ASSERT_EQ(eval(decls, "lib.test()"), "2");
}

TEST_F(cFuncIntegTest, strings) {
    const std::string decls = R"SRC(
    :c("const char* greet(const char* name)")
    greet(name str) str
    :c("size_t lenOf(const char* it)")
    len(it str) ctype.uint64
    :c("const char* findNothing()")
    find() str
    :c("const char* findNothing()")
    findPtr() ctype.ptr
    :c("int fill(char* to, int size)")
    fill(to ctype.buf, size int) int
    :c("int lenOfWide(const wchar_t*)")
    lenWide(it str) int
    :c("const wchar_t* echoWide(const wchar_t*)")
    echoWide(it str) str
    test() str
        b := ctype.buf(16)
        fill(b, b.len())
        ret b.toStr()
)SRC";
    ASSERT_EQ(eval(decls, "lib.greet(\"byeol\")"), "hello byeol");
    ASSERT_EQ(eval(decls, "lib.greet(lib.greet(\"a\"))"), "hello hello a");
    ASSERT_EQ(eval(decls, "lib.len(\"별이\")"), "6");
    ASSERT_EQ(eval(decls, "lib.lenWide(\"별이\")"), "2");
    ASSERT_EQ(eval(decls, "lib.echoWide(\"별 a 🏁\")"), "별 a 🏁");
    ASSERT_EQ(eval(decls, "lib.test()"), "filled");
    ASSERT_EQ(eval(decls, "lib.findPtr().isNul()"), "true");
    expectErr(decls, "lib.find()", C_NUL_STR);
}

TEST_F(cFuncIntegTest, arrays) {
    const std::string decls = R"SRC(
    :c("int sumInts(const int* it, int len)")
    sum(it int[], len int) int
    :c("void doubleInts(int* it, int len)")
    double(it int[], len int) void
    :c("void setOuts(int* a, double* b, long long* c)")
    setOuts(a int[], b ctype.float64[], c ctype.int64[]) void
    :c("int lenOfAll(const char* const* names, int len)")
    lenAll(names str[], len int) int
    testDouble() int
        a := {1, 2, 3}
        double(a, a.len())
        ret a[0] * 100 + a[1] * 10 + a[2]
    testOuts() str
        a := {0}
        b := {0 as ctype.float64}
        c := {0 as ctype.int64}
        setOuts(a, b, c)
        ret (a[0] as str) + " " + (b[0] as str) + " " + (c[0] as str)
)SRC";
    ASSERT_EQ(eval(decls, "lib.sum({1, 2, 3}, 3)"), "6");
    ASSERT_EQ(eval(decls, "lib.testDouble()"), "246");
    ASSERT_EQ(eval(decls, "lib.testOuts()"), "1 0.1 5000000000");
    ASSERT_EQ(eval(decls, "lib.lenAll({\"ab\", \"cde\"}, 2)"), "5");
}

TEST_F(cFuncIntegTest, variadic) {
    const std::string decls = R"SRC(
    :c("int variadicSum(int count, ...)")
    sum(n int, a int, b int) int
    :c("int variadicSum(int count, ...)")
    sum(n int) int
)SRC";
    ASSERT_EQ(eval(decls, "lib.sum(2, 30, 4)"), "34");
    ASSERT_EQ(eval(decls, "lib.sum(0)"), "0");
    expectWrong(R"SRC(
    :c("int variadicSum(int count, ...)")
    sum(n int, a flt) int
)SRC",
        C_WRONG_VARIADIC, "'a'");
}

TEST_F(cFuncIntegTest, typedefOnLib) {
    make()
        .parse(R"SRC(
        :clib("testclib")
        :c("typedef int I; typedef I *PI;")
        def lib
            :c("I addInt(I a, I b)")
            add(a int, b int) int
        main() int: lib.add(3, 4)
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 7);
}

TEST_F(cFuncIntegTest, secondNameOfLib) {
    make()
        .parse(R"SRC(
        :clib("notExist", "testclib")
        def lib
            :c("int addInt(int a, int b)")
            add(a int, b int) int
        main() int: lib.add(3, 4)
    )SRC")
        .shouldVerified(true);
    ASSERT_EQ(*run()->cast<nint>(), 7);
}

// mistakes should be found before main() runs:

TEST_F(cFuncIntegTest, signatureNegative) {
    expectWrong(R"SRC(
    :c("int addInt(int a, int b)")
    add(a int) int
)SRC",
        C_PARAM_LEN_NOT_MATCH, "2");
    expectWrong(R"SRC(
    :c("int addInt(int a, int b)")
    add(a int, b str) int
)SRC",
        C_PARAM_NOT_MATCH, "'b' is 'str'");
    expectWrong(R"SRC(
    :c("int addInt(int a, int b)")
    add(a int, b int) str
)SRC",
        C_RET_NOT_MATCH, "`int` of byeol");
    expectWrong(R"SRC(
    :c("unsigned int maxUint()")
    max() int
)SRC",
        C_RET_NOT_MATCH, "`ctype.int64` of byeol");
    expectWrong(R"SRC(
    :c("double sumDouble(double a, float b, int c)")
    sum(a ctype.float64, b flt, c int) flt
)SRC",
        C_RET_NOT_MATCH, "`ctype.float64` of byeol");
    expectWrong(R"SRC(
    :c("void increase()")
    increase() int
)SRC",
        C_RET_NOT_MATCH, "`void` of byeol");
    expectWrong(R"SRC(
    :c("int fill(char* to, int size)")
    fill(to str, size int) int
)SRC",
        C_PARAM_NOT_MATCH, "`ctype.buf` of byeol");
    expectWrong(R"SRC(
    :c("void setOuts(int* a, double* b, long long* c)")
    setOuts(a int[], b flt[], c int[]) void
)SRC",
        C_PARAM_NOT_MATCH, "`ctype.int64[]` of byeol");
}

TEST_F(cFuncIntegTest, declarationNegative) {
    expectWrong(R"SRC(
    :c("int addInt(int a, int b")
    add(a int, b int) int
)SRC",
        C_SYNTAX_ERR, "`)` is expected");
    expectWrong(R"SRC(
    :c("int addInt(int a, integer b)")
    add(a int, b int) int
)SRC",
        C_UNKNOWN_TYPE, "integer");
    expectWrong(R"SRC(
    :c("typedef int I")
    add(a int, b int) int
)SRC",
        C_NOT_FUNC, "add");
    expectWrong(R"SRC(
    :c("int addInt(int a, int b)")
    add(a int, b int) int: a + b
)SRC",
        C_FUNC_HAS_BODY, "add");
    expectWrong(R"SRC(
    :c(3)
    add(a int, b int) int
)SRC",
        ANNOTATION_NEEDS_STR, ":c");
}

TEST_F(cFuncIntegTest, libNegative) {
    expectWrong(R"SRC(
    :c("int noSuchFunc(int a)")
    add(a int) int
)SRC",
        C_FUNC_NOT_FOUND, "noSuchFunc");

    make()
        .negative()
        .parse(R"SRC(
        :clib("noSuchLib")
        def lib
            :c("int addInt(int a, int b)")
            add(a int, b int) int
        main() int: 0
    )SRC")
        .shouldVerified(false);
    ASSERT_TRUE(getReport().inErr(C_LIB_NOT_FOUND));

    make()
        .negative()
        .parse(R"SRC(
        def lib
            :c("int addInt(int a, int b)")
            add(a int, b int) int
        main() int: 0
    )SRC")
        .shouldVerified(false);
    ASSERT_TRUE(getReport().inErr(C_FUNC_WITHOUT_LIB));

    make()
        .negative()
        .parse(R"SRC(
        :clib("testclib")
        :clib("c")
        def lib
            a int
        main() int: 0
    )SRC")
        .shouldVerified(false);
    ASSERT_TRUE(getReport().inErr(ANNOTATION_TWICE));

    make()
        .negative()
        .parse(R"SRC(
        :clib("testclib")
        main() int: 0
    )SRC")
        .shouldVerified(false);
    ASSERT_TRUE(getReport().inErr(CLIB_ONLY_FOR_DEF));
}

TEST_F(cFuncIntegTest, duplicatedFuncNegative) {
    expectWrong(R"SRC(
    :c("int addInt(int a, int b)")
    add(a int, b int) int
    :c("int addInt(int a, int b)")
    add(a int, b int) int
)SRC",
        ALREADY_DEFINED_FUNC, "add");
}

TEST_F(cFuncIntegTest, wrongCallNegative) {
    make()
        .negative()
        .parse(R"SRC(
        :clib("testclib")
        def lib
            :c("int addInt(int a, int b)")
            add(a int, b int) int
        main() int: lib.add("a", 3)
    )SRC")
        .shouldVerified(false);
}

TEST_F(cFuncIntegTest, typedefOfArr) {
    ASSERT_EQ(eval(R"SRC(
    :c("int lenOfFixed(const fixedName it)")
    lenOf(it str) int
)SRC",
                  "lib.lenOf(\"star\")", ":c(\"typedef char fixedName[16]\")\n"),
        "4");
}

TEST_F(cFuncIntegTest, strForAnyBytes) {
    ASSERT_EQ(eval(R"SRC(
    :c("int sizeOfAny(const void* it)")
    size(it str) int
    :c("int sizeOfAny(const void* it)")
    size(it ctype.buf) int
)SRC",
                  "lib.size(\"star\") * 10 + lib.size(ctype.buf(\"moon!\"))"),
        "45");
}

TEST_F(cFuncIntegTest, fltOutOfRange) {
    expectErr(R"SRC(
    :c("float echoFlt(float it)")
    echo(it ctype.float64) flt
)SRC",
        "lib.echo(\"1e300\" as ctype.float64)", NUM_OUT_OF_RANGE);
    ASSERT_TRUE(getReport().inErr(C_ARG_FAILED));
}

TEST_F(cFuncIntegTest, twiceOrInsideOfFunc) {
    expectWrong(R"SRC(
    :c("int addInt(int a, int b)")
    :c("int addInt(int a, int b)")
    add(a int, b int) int
)SRC",
        ANNOTATION_TWICE, ":c");
    make()
        .negative()
        .parse(R"SRC(
        main() int
            :c("int abs(int n)")
            abs(n int) int
            0
    )SRC")
        .shouldVerified(false);
    ASSERT_TRUE(getReport().inErr(C_FUNC_WITHOUT_LIB));
}

TEST_F(cFuncIntegTest, typedefOfItself) {
    expectWrong(R"SRC(
    :c("typedef foo* foo")
    def foo: ;
    :c("int isNulCounter(foo it)")
    isNul(it foo) int
)SRC",
        C_UNKNOWN_TYPE, "foo");
    expectWrong(R"SRC(
    :c("typedef foo (*foo)(int)")
    foo(n int) int
    :c("int isNulCounter(foo f)")
    isNul(f foo) int
)SRC",
        C_UNKNOWN_TYPE, "foo");
}

TEST_F(cFuncIntegTest, voidOnlyForReturn) {
    expectWrong(R"SRC(
    :c("int sizeOfAny(const void* it)")
    size(it byte[]) int
)SRC",
        C_PARAM_NOT_MATCH, "ctype.ptr");
}
