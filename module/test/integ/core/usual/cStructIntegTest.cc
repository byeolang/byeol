#include "test/cBindingTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct cStructIntegTest: public cBindingTest {
        const std::string vec = R"SRC(
:c("typedef struct { int x; int y; } vec")
def vec
    x int
    y int
)SRC";
        const std::string person = vec + R"SRC(
:c("typedef struct person { char name[16]; signed char age; double height; vec pos; int scores[3]; void* tag; } person")
def person
    name str
    age int
    height ctype.float64
    pos := vec()
    scores int[]
    tag ctype.ptr
)SRC";
    };
} // namespace

TEST_F(cStructIntegTest, byValue) {
    ASSERT_EQ(eval(R"SRC(
    :c("vec addVec(vec a, vec b)")
    add(a vec, b vec) vec
    test() int
        a := vec()
        a.x = 1
        a.y = 2
        b := vec()
        b.x = 30
        b.y = 40
        res := add(a, b)
        ret res.x * 100 + res.y
)SRC",
                  "lib.test()", vec),
        "3142");
}

TEST_F(cStructIntegTest, byPointer) {
    ASSERT_EQ(eval(R"SRC(
    :c("void moveVec(vec* it, int dx)")
    move(it vec, dx int) void
    :c("int sumVec(const vec* it)")
    sum(it vec) int
    test() int
        a := vec()
        a.x = 1
        move(a, 5)
        if a.x != 6: ret 1
        a.y = 4
        if sum(a) != 10: ret 2
        b := vec()
        if b.x != 0: ret 3
        ret 0
)SRC",
                  "lib.test()", vec),
        "0");
}

TEST_F(cStructIntegTest, returnedPointer) {
    ASSERT_EQ(eval(R"SRC(
    :c("vec* getSharedVec()")
    get() vec
    :c("vec* getNulVec()")
    getNul() vec
    :c("void moveVec(vec* it, int dx)")
    move(it vec, dx int) void
    :c("int sumVec(const vec* it)")
    sum(it vec) int
    test() int
        a := get()
        before := a.x
        a.y = 9
        move(a, 5)
        if a.x != before: ret 1
        a.sync()
        if a.x != before + 5: ret 2
        if get().y != 9: ret 3
        if !getNul().isNul(): ret 4
        if a.isNul(): ret 5
        if sum(getNul()) != -1: ret 6
        ret 0
)SRC",
                  "lib.test()", vec),
        "0");
}

TEST_F(cStructIntegTest, keptByC) {
    ASSERT_EQ(eval(R"SRC(
    :c("void keepVec(vec* it)")
    keep(it vec) void
    :c("void moveKept()")
    moveKept() void
    :c("int sumVec(const vec* it)")
    sum(it vec) int
    test() int
        a := vec()
        keep(a)
        moveKept()
        a.y = 7
        if sum(a) != 107: ret 1
        a.sync()
        if a.x != 100: ret 2
        ret a.y
)SRC",
                  "lib.test()", vec),
        "7");
}

TEST_F(cStructIntegTest, fieldsOfEveryKind) {
    ASSERT_EQ(eval(R"SRC(
    :c("void growUp(person* it)")
    grow(it person) void
    :c("person makePerson(const char* name)")
    make(name str) person
    testGrow() str
        p := person()
        p.name = "amy"
        p.age = 3
        p.height = 1.5
        p.pos.y = 4
        p.scores = {1, 2}
        pos := p.pos
        grow(p)
        ret p.name + " " + (p.age as str) + " " + (p.height as str) + " " + (pos.x as str) + " " + (p.scores[2] as str) + " " + (p.tag.isNul() as str)
    testMake() str
        p := make("kim")
        ret p.name + (p.age as str) + (p.pos.y as str) + (p.scores[1] as str) + (p.scores.len() as str)
    test() str: testGrow() + "/" + testMake()
)SRC",
                  "lib.test()", person),
        "Bmy 4 2 8 3 true/kim7493");
}

TEST_F(cStructIntegTest, mixedRegisters) {
    ASSERT_EQ(eval(R"SRC(
    :c("mixed swapMixed(mixed it)")
    swap(it mixed) mixed
    test() str
        a := mixed()
        a.a = 7.0
        a.b = 3
        b := swap(a)
        ret (b.a as int) as str + "," + (b.b as str)
)SRC",
                  "lib.test()", R"SRC(
:c("struct mixed { float a; int b; }; typedef struct mixed mixed;")
def mixed
    a flt
    b int
)SRC"),
        "3,7");
}

TEST_F(cStructIntegTest, arrayOfStructs) {
    ASSERT_EQ(eval(R"SRC(
    :c("void moveVec(vec* it, int dx)")
    move(it vec[], dx int) void
    test() int
        a := vec()
        a.x = 1
        all := {a, vec()}
        move(all, 5)
        ret all[0].x * 10 + all[1].x
)SRC",
                  "lib.test()", vec),
        "60");
}

TEST_F(cStructIntegTest, helpers) {
    ASSERT_EQ(eval(R"SRC(
    test() str
        a := vec()
        a.y = 3
        ret (a.getSize() as str) + (a.getPtr().getInt(1) as str) + (a.isNul() as str)
)SRC",
                  "lib.test()", vec),
        "83false");
}

TEST_F(cStructIntegTest, valueNotFitNegative) {
    const std::string decls = R"SRC(
    :c("void growUp(person* it)")
    grow(it person) void
    test1() int
        p := person()
        p.name = "too long to be in it"
        grow(p)
        0
    test2() int
        p := person()
        p.age = 300
        grow(p)
        0
    test3() int
        p := person()
        p.scores = {1, 2, 3, 4}
        grow(p)
        0
)SRC";
    eval(decls, "lib.test1()", person);
    ASSERT_TRUE(getReport().inErr(C_TOO_LONG));
    eval(decls, "lib.test2()", person);
    ASSERT_TRUE(getReport().inErr(NUM_OUT_OF_RANGE));
    eval(decls, "lib.test3()", person);
    ASSERT_TRUE(getReport().inErr(C_TOO_LONG));
}

TEST_F(cStructIntegTest, fieldsNegative) {
    const std::string decls = R"SRC(
    :c("int sumVec(const vec* it)")
    sum(it vec) int
)SRC";
    expectWrong(decls, C_FIELD_NOT_EXIST, "'y'", R"SRC(
:c("typedef struct { int x; int y; } vec")
def vec
    x int
)SRC");
    expectWrong(decls, C_FIELD_NOT_MATCH, "'vec.y' is 'str'", R"SRC(
:c("typedef struct { int x; int y; } vec")
def vec
    x int
    y str
)SRC");
    expectWrong(decls, C_FIELD_NOT_MATCH, "`ctype.int64` of byeol", R"SRC(
:c("typedef struct { unsigned int x; int y; } vec")
def vec
    x int
    y int
)SRC");
    expectWrong(decls, C_FIELD_EXTRA, "'vec.z'", R"SRC(
:c("typedef struct { int x; int y; } vec")
def vec
    x int
    y int
    z int
)SRC");
}

TEST_F(cStructIntegTest, copyHasItsOwnMemory) {
    ASSERT_EQ(eval(R"SRC(
    :c("void moveVec(vec* it, int dx)")
    move(it vec, dx int) void
    test() int
        a := vec()
        a.x = 100
        move(a, 0)
        b := vec(a)
        b.x = 200
        move(a, 1)
        move(b, 10)
        ret a.x * 1000 + b.x
)SRC",
                  "lib.test()", vec),
        "101210");
}

TEST_F(cStructIntegTest, pointsToItself) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef struct chained chained; struct chained { chained* follow; int val; };")
    def chained
        follow ctype.ptr
        val int
    :c("int sumChain(chained* it)")
    sum(it chained) int
    test() int
        a := chained()
        a.val = 1
        b := chained()
        b.val = 20
        b.follow = a.getPtr()
        ret sum(b)
)SRC",
                  "lib.test()"),
        "21");
}

TEST_F(cStructIntegTest, setPtrReadsWhatIsThere) {
    ASSERT_EQ(eval(R"SRC(
    :c("struct vec* getSharedVec()")
    get() ctype.ptr
    :c("int sumVec(const vec* it)")
    sum(it vec) int
    test() int
        a := vec()
        a.setPtr(get())
        a.y = 9
        ret sum(a) - a.x
)SRC",
                  "lib.test()", vec),
        "9");
}

TEST_F(cStructIntegTest, structsPointingToEachOther) {
    std::string decls;
    const int COUNT = 12;
    for(int n = 0; n < COUNT; n++) {
        decls += "struct n" + to_string(n) + " { int v; ";
        for(int m = 0; m < COUNT; m++)
            decls += "struct n" + to_string(m) + "* p" + to_string(m) + "; ";
        decls += "}; ";
    }
    // it would take hours if every path was followed.
    ASSERT_EQ(eval("    :c(\"int sizeOfAny(const void* it)\")\n    size(it str) int\n"
                   "    :c(\"int isNulCounter(struct n0* it)\")\n    isNul(it ctype.ptr) int\n",
                  "lib.isNul(ctype.ptr())", ":c(\"" + decls + "\")\n"),
        "1");
}

TEST_F(cStructIntegTest, fullArrOfCharWithoutEnd) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef struct { char tag[4]; int val; } tagged")
    def tagged
        tag str
        val int
    :c("void setTag(tagged* it)")
    set(it tagged) void
    test() str
        a := tagged()
        set(a)
        set(a)
        ret a.tag + (a.val as str)
)SRC",
                  "lib.test()"),
        "abcd2");
}

TEST_F(cStructIntegTest, structInsideOfLib) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef struct { int x; int y; } vec")
    def vec
        x int
        y int
    :c("typedef struct { vec from; vec to; } line")
    def line
        from := lib.vec()
        to := lib.vec()
    :c("int sizeOfAny(const line* it)")
    size(it line) int
)SRC",
                  "lib.line().getSize()"),
        "16");
}

TEST_F(cStructIntegTest, verifiedWithoutUse) {
    expectWrong(R"SRC(
    :c("typedef struct { int x; int y; } vec")
    def vec
        x str
        y int
)SRC",
        C_FIELD_NOT_MATCH, "vec.x");
}

TEST_F(cStructIntegTest, oneOfManyDeclarations) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef struct { int n; } inner; typedef struct { int n; inner v[2]; } outer")
    def outer
        n int
        v inner[]
)SRC",
                  "lib.outer().getSize()", R"SRC(
:c("typedef struct { int n; } inner")
def inner
    n int
)SRC"),
        "12");
}

TEST_F(cStructIntegTest, structFieldInsideOfLib) {
    ASSERT_EQ(eval(R"SRC(
    :c("typedef struct { int x; int y; } vec")
    def vec
        x int
        y int
    :c("typedef struct { vec from; vec to; } line")
    def line
        from := lib.vec()
        to := lib.vec()
    :c("line makeLine(int n)")
    make(n int) line
    :c("int sumVec(const line* it)")
    sum(it line) int
)SRC",
                  "use()", R"SRC(
use() str
    l := lib.make(1)
    ret (l.from.y as str) + (l.to.x as str) + (lib.sum(l) as str)
)SRC"),
        "233");
}

TEST_F(cStructIntegTest, callbackTakesItsStruct) {
    ASSERT_EQ(eval(R"SRC(
    :c("int runOps(ops* it)")
    run(it ops) int
    test() int
        it := ops()
        it.n = 5
        it.f = lib.twice
        ret run(it)
    twice(it ops) int: it.n * 2
)SRC",
                  "lib.test()", R"SRC(
:c("typedef struct ops { int (*f)(struct ops*); int n; } ops")
def ops
    f := onOps
    n int
onOps(it ops) int
)SRC"),
        "10");
}

TEST_F(cStructIntegTest, syncReadsEveryField) {
    ASSERT_EQ(eval(R"SRC(
    :c("vec* getSharedVec()")
    shared() vec
    :c("int sumVec(const vec* it)")
    sum(it vec) int
    test() str
        v := shared()
        old := v.x + v.y
        v.x = 50
        v.sync()
        ret ((v.x + v.y == old) as str) + ((sum(v) == old) as str)
)SRC",
                  "lib.test()", vec),
        "truetrue");
}

TEST_F(cStructIntegTest, changedWhileCHasIt) {
    ASSERT_EQ(eval(R"SRC(
    :c("int runVoid(void (*f)(void*), vec* data)")
    run(f onRun, data vec) int
    :c("int sumVec(const vec* it)")
    sum(it vec) int
    test() int
        run(change, shared)
        ret sum(shared)
    change(data ctype.ptr) void: shared.x = 50
)SRC",
                  "lib.test()", vec + R"SRC(
onRun(data ctype.ptr) void
shared := vec()
)SRC"),
        "50");
}

TEST_F(cStructIntegTest, nulHasNothingToWrite) {
    ASSERT_EQ(eval(R"SRC(
    :c("vec* getNulVec()")
    get() vec
    test() str
        v := get()
        v.x = 1
        ret (v.getPtr().isNul() as str) + (v.isNul() as str)
)SRC",
                  "lib.test()", vec),
        "truetrue");
}

TEST_F(cStructIntegTest, bothSidesChangeOneNestedStruct) {
    ASSERT_EQ(eval(R"SRC(
    :c("line* getSharedLine()")
    shared() line
    :c("void moveSharedLine(int n)")
    move(n int) void
    :c("int sumLine(const line* it)")
    sum(it line) int
    test() int
        l := shared()
        l.from.y = 100
        l.to.x = 0
        l.to.y = 0
        move(9)
        ret sum(l)
)SRC",
                  "lib.test()", vec + R"SRC(
:c("typedef struct { vec from; vec to; } line")
def line
    from := vec()
    to := vec()
)SRC"),
        "109");
}
