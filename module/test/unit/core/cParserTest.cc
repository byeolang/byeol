#include "core/bridge/c/cNames.hpp"
#include "core/bridge/c/parse/cParser.hpp"
#include "test/byeolTest.hpp"

using namespace by;
using namespace std;

namespace {
    struct cParserTest: public byeolTest {
        /** @return `name: type` of every declaration. */
        std::string parse(const std::string& src) {
            cParser p(src);
            std::string ret;
            for(const cDecl& e: p.parse())
                ret += (ret.empty() ? "" : " | ") + e.name + ": " + e.type->resolve(cNames::getBuiltIns())->toStr();
            return p.getErr().empty() ? ret : "err: " + p.getErr();
        }

        nbool isErr(const std::string& src, const std::string& why) {
            const std::string& res = parse(src);
            nbool ret = res.find("err: ") == 0 && res.find(why) != std::string::npos;
            if(!ret) std::cout << src << " --> " << res << "\n";
            return ret;
        }
    };
} // namespace

TEST_F(cParserTest, functions) {
    ASSERT_EQ(parse("int abs(int n);"), "abs: int (int)");
    ASSERT_EQ(parse("int rand(void)"), "rand: int (void)");
    ASSERT_EQ(parse("int rand()"), "rand: int (void)");
    ASSERT_EQ(parse("const char* getenv(const char *name)"), "getenv: const char * (const char *)");
    ASSERT_EQ(parse("int printf(const char* fmt, ...);"), "printf: int (const char *, ...)");
    ASSERT_EQ(parse("extern __declspec(dllimport) int __stdcall f(int) __attribute__((x));"), "f: int (int)");
    ASSERT_NE(parse("SQLITE_API int abs(int)").find("`SQLITE_API` looks like a macro"), string::npos);
    ASSERT_EQ(parse("__declspec(dllimport) int WINAPI f(int /* x */); // tail"), "f: int (int)");
}

TEST_F(cParserTest, wordsOfNumberAreInAnyOrder) {
    ASSERT_EQ(parse("long unsigned int f(unsigned, short int, long long int, signed char, int long)"),
        "f: unsigned long (unsigned int, short, long long, signed char, long)");
    ASSERT_TRUE(isErr("short long f()", "don't match"));
    ASSERT_TRUE(isErr("unsigned float f()", "don't match"));
    ASSERT_TRUE(isErr("long double f()", "long double"));
}

TEST_F(cParserTest, pointers) {
    ASSERT_EQ(parse("void f(const char* const* a, char **b, int c[], const int d[3], void *const e)"),
        "f: void (const char *const *, char **, int *, const int *, void *)");
    ASSERT_EQ(parse("void* f(char const* a)"), "f: void * (const char *)");
}

TEST_F(cParserTest, functionPointers) {
    ASSERT_EQ(parse("typedef int (*cb)(void*, int);"), "cb: int (*)(void *, int)");
    ASSERT_EQ(parse("void qsort(void* base, size_t n, size_t size, int (*cmp)(const void*, const void*));"),
        "qsort: void (void *, size_t, size_t, int (*)(const void *, const void *))");
    ASSERT_EQ(parse("void (*signal(int sig, void (*func)(int)))(int);"), "signal: void (*)(int) (int, void (*)(int))");
}

TEST_F(cParserTest, structs) {
    ASSERT_EQ(parse("typedef struct { int x; int y; } POINT;"), "POINT: POINT");
    ASSERT_EQ(parse("typedef struct tagP { int x, *y; } P, *LPP"), "P: struct tagP | LPP: struct tagP *");
    ASSERT_EQ(parse("struct p { char name[32]; int m[2][3]; };"), ": struct p");
    ASSERT_EQ(parse("typedef struct sqlite3 sqlite3; int f(struct sqlite3* db)"),
        "sqlite3: struct sqlite3 | f: int (struct sqlite3 *)");
}

TEST_F(cParserTest, enums) {
    ASSERT_EQ(parse("typedef enum { A, B = 3 } kind; enum kind f(enum kind k)"), "kind: int | f: int (int)");
}

TEST_F(cParserTest, structWhichPointsToItself) {
    cDecls decls = cParser("typedef struct node { struct node* next; int val; } node;").parse();
    ASSERT_EQ(decls.size(), 1);
    cNames names = cNames::getBuiltIns();
    names.add(decls);
    tstr<cType> resolved = cParser("node* f(node a, struct node b)").parse()[0].type->resolve(names);
    ASSERT_EQ(resolved->toStr(), "struct node * (struct node, struct node)");
    ASSERT_EQ(resolved->getUnknown(), "");
}

TEST_F(cParserTest, unknownNameNegative) {
    ASSERT_EQ(cParser("int f(const chr* x)").parse()[0].type->resolve(cNames::getBuiltIns())->getUnknown(), "chr");
}

TEST_F(cParserTest, syntaxErrNegative) {
    ASSERT_TRUE(isErr("", "nothing"));
    ASSERT_TRUE(isErr("int f(int a", "`)` is expected"));
    ASSERT_TRUE(isErr("int f(int a int b)", "`)` is expected"));
    ASSERT_TRUE(isErr("int f(int) { return 0; }", "without its body"));
    ASSERT_TRUE(isErr("#include <stdio.h>", "preprocessor"));
    ASSERT_TRUE(isErr("f(int)", ""));
    ASSERT_TRUE(isErr("union u f(int)", "union"));
    ASSERT_TRUE(isErr("struct a { int x: 3; };", "bit field"));
    ASSERT_TRUE(isErr("struct a { int x[]; };", "length"));
    ASSERT_TRUE(isErr("struct a { int x[LEN]; };", "length"));
    ASSERT_TRUE(isErr("struct a { int x[0]; };", "length"));
    ASSERT_TRUE(isErr("struct a { };", "without fields"));
    ASSERT_TRUE(isErr("static int f(int)", "static"));
    ASSERT_TRUE(isErr("int f(void a)", "void"));
    ASSERT_TRUE(isErr(std::string(10000, '('), ""));
    ASSERT_TRUE(isErr("int " + std::string(10000, '(') + "*", ""));
}
