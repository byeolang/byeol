// functions which tests of the C binding call.
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <string>

#ifdef _WIN32
#    define EXPORT extern "C" __declspec(dllexport)
#else
#    define EXPORT extern "C" __attribute__((visibility("default")))
#endif

// numbers:
EXPORT int addInt(int a, int b) { return a + b; }

EXPORT signed char negSchar(signed char a) { return -a; }

EXPORT unsigned char nextUchar(unsigned char a) { return a + 1; }

EXPORT char nextChar(char a) { return a + 1; }

EXPORT unsigned short nextUshort(unsigned short a) { return a + 1; }

EXPORT unsigned int maxUint() { return UINT32_MAX; }

EXPORT long long mulLonglong(long long a, long long b) { return a * b; }

EXPORT unsigned long long maxUlonglong() { return UINT64_MAX; }

EXPORT size_t lenOf(const char* it) { return strlen(it); }

EXPORT float halfFlt(float a) { return a / 2; }

EXPORT double sumDouble(double a, float b, int c) { return a + b + c; }

EXPORT bool notBool(bool a) { return !a; }

EXPORT double sumMany(int a, double b, long long c, float d, int e, double f, int g, int h, int i, int j, double k) {
    return a + b + c + d + e + f + g + h + i + j + k;
}

EXPORT int variadicSum(int count, ...) {
    va_list args;
    va_start(args, count);
    int ret = 0;
    for(int n = 0; n < count; n++)
        ret += va_arg(args, int);
    va_end(args);
    return ret;
}

// strings and memory:
static int counter = 0;

EXPORT void increase() { counter++; }

EXPORT int getCounter() { return counter; }

EXPORT const char* greet(const char* name) {
    static char buf[64];
    snprintf(buf, sizeof(buf), "hello %s", name);
    return buf;
}

EXPORT const char* findNothing() { return nullptr; }

EXPORT int fill(char* to, int size) { return snprintf(to, size, "filled"); }

EXPORT int lenOfWide(const wchar_t* it) { return (int) wcslen(it); }

EXPORT const wchar_t* echoWide(const wchar_t* it) {
    static wchar_t buf[64];
    wcsncpy(buf, it, 63);
    return buf;
}

EXPORT int sumInts(const int* it, int len) {
    int ret = 0;
    for(int n = 0; n < len; n++)
        ret += it[n];
    return ret;
}

EXPORT void doubleInts(int* it, int len) {
    for(int n = 0; n < len; n++)
        it[n] *= 2;
}

EXPORT void setOuts(int* a, double* b, long long* c) {
    *a = 1;
    *b = 0.1;
    *c = 5000000000;
}

EXPORT int lenOfAll(const char* const* names, int len) {
    int ret = 0;
    for(int n = 0; n < len; n++)
        ret += (int) strlen(names[n]);
    return ret;
}

EXPORT void* echoPtr(void* it) { return it; }

// a handle:
struct counterHandle {
    int val;
};

EXPORT int openCounter(int from, counterHandle** out) {
    if(from < 0) return -1;
    *out = new counterHandle{from};
    return 0;
}

EXPORT counterHandle* makeCounter(int from) { return from < 0 ? nullptr : new counterHandle{from}; }

EXPORT int nextCounter(counterHandle* it) { return ++it->val; }

EXPORT void closeCounter(counterHandle** it) {
    delete *it;
    *it = nullptr;
}

EXPORT int isNulCounter(const counterHandle* it) { return it == nullptr; }

// structs:
struct vec {
    int x;
    int y;
};

struct person {
    char name[16];
    signed char age;
    double height;
    vec pos;
    int scores[3];
    void* tag;
};

EXPORT vec addVec(vec a, vec b) { return {a.x + b.x, a.y + b.y}; }

EXPORT void moveVec(vec* it, int dx) { it->x += dx; }

EXPORT int sumVec(const vec* it) { return it ? it->x + it->y : -1; }

EXPORT vec* getSharedVec() {
    static vec inner = {1, 2};
    return &inner;
}

EXPORT vec* getNulVec() { return nullptr; }

static vec* kept = nullptr;

EXPORT void keepVec(vec* it) { kept = it; }

EXPORT void moveKept() { kept->x += 100; }

EXPORT void growUp(person* it) {
    it->age++;
    it->height += 0.5;
    it->pos.x = it->pos.y * 2;
    it->scores[2] = it->scores[0] + it->scores[1];
    it->name[0] = 'B';
}

EXPORT person makePerson(const char* name) {
    person ret = {};
    strncpy(ret.name, name, 15);
    ret.age = 7;
    ret.pos = {3, 4};
    ret.scores[1] = 9;
    return ret;
}

struct mixed {
    float a;
    int b;
};

EXPORT mixed swapMixed(mixed it) { return {(float) it.b, (int) it.a}; }

// callbacks:
typedef int (*binary)(int, int);
typedef int (*onEach)(const char* name, void* data);

EXPORT int applyTwice(binary f, int a, int b) { return f(f(a, b), b); }

static binary stored = nullptr;

EXPORT void storeBinary(binary f) { stored = f; }

EXPORT int callStored(int a, int b) { return stored ? stored(a, b) : -1; }

EXPORT int eachName(onEach f, void* data) {
    const char* names[] = {"a", "bc", "def"};
    int ret = 0;
    for(const char* e: names)
        ret += f(e, data);
    return ret;
}

struct hooks {
    int base;
    binary onAdd;
};

EXPORT int runHooks(const hooks* it) { return it->onAdd ? it->onAdd(it->base, 1) : -1; }

typedef int (*onVec)(const vec* it);

EXPORT int visitVec(onVec f) {
    vec v = {30, 4};
    return f(&v);
}

EXPORT void sortInts(int* it, int len, int (*cmp)(const void*, const void*)) { qsort(it, len, sizeof(int), cmp); }

// callbacks which return something else than a number:
EXPORT int lenOfName(const char* (*f)(int) ) {
    const char* first = f(1);
    std::string copied = first;
    void* noise[64];
    for(auto& e: noise) // what a released string had is overwritten.
        e = memset(malloc(copied.size() + 1), 'x', copied.size() + 1);
    int ret = copied == first ? (int) strlen(first) : -1;
    for(auto& e: noise)
        free(e);
    return ret;
}

EXPORT int runVoid(void (*f)(void* data), void* data) {
    f(data);
    f(data);
    return 2;
}

typedef char fixedName[16];

EXPORT int lenOfFixed(const fixedName it) { return (int) strlen(it); }

EXPORT int variadicCall(int count, ...) {
    va_list va;
    va_start(va, count);
    binary f = va_arg(va, binary);
    vec* v = va_arg(va, vec*);
    counterHandle* handle = va_arg(va, counterHandle*);
    va_end(va);
    return f(v->x, v->y) * 100 + (handle ? handle->val : 0);
}

struct chained {
    chained* follow;
    int val;
};

EXPORT int sumChain(chained* it) {
    int ret = 0;
    for(; it; it = it->follow)
        ret += it->val;
    return ret;
}

struct tagged {
    char tag[4];
    int val;
};

EXPORT void setTag(tagged* it) {
    memcpy(it->tag, "abcd", 4);
    it->val++;
}

EXPORT int sizeOfAny(const void* it) { return (int) strlen((const char*) it); }

EXPORT float echoFlt(float it) { return it; }

EXPORT void visitInts(int* it, int len, void (*f)(int n)) {
    for(int n = 0; n < len; n++) {
        f(it[n]);
        it[n]++;
    }
}

struct ops {
    int (*f)(ops*);
    int n;
};

EXPORT int runOps(ops* it) { return it->f(it); }

struct line {
    vec from;
    vec to;
};

EXPORT line makeLine(int n) {
    return {
        {n,     n + 1},
        {n + 2, n + 3}
    };
}

static line sharedLine = {
    {1, 2},
    {3, 4}
};

EXPORT line* getSharedLine() { return &sharedLine; }

EXPORT void moveSharedLine(int n) { sharedLine.from.x = n; }

EXPORT int sumLine(const line* it) { return it->from.x + it->from.y + it->to.x + it->to.y; }
