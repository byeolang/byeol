# C 라이브러리 사용하기 {#ae-c-binding}

이미 만들어진 C 라이브러리(`.dll`, `.so`, `.dylib`)의 함수를 byeol 코드에서 바로 호출하는 방법을 설명합니다. C 코드를 따로 작성하거나 컴파일러를 설치할 필요가 없어요.

---

## 첫 번째 호출

C 표준 수학 라이브러리의 `pow()`를 불러봅시다.

```
@style: language-byeol verified
:clib("m")
def math
    :c("double pow(double x, double y)")
    pow(x ctype.float64, y ctype.float64) ctype.float64

main() void
    print(math.pow(2.0, 10.0) as str)
```

`:`으로 시작하는 줄이 annotation이며, <b>바로 아래에 있는 정의 하나</b>에 붙습니다.

* `:clib("이름")` 은 객체에 붙입니다. 이 객체의 C 함수를 어느 라이브러리에서 찾을지 정합니다.
* `:c("선언")` 은 함수에 붙입니다. C 헤더에 적힌 함수 선언을 그대로 옮겨 적으면 됩니다.

같은 함수를 C와 byeol 양쪽으로 두 번 적는 이유는 정확성 때문입니다. byeol은 실행하기 전에 두 선언을 비교하고, 인자 개수나 타입이 어긋나면 에러로 알려줍니다.

---

## annotation 규칙

* 한 줄에 하나씩, 줄의 맨 앞에 씁니다. `:`과 이름은 붙여 씁니다.
* 여러 줄을 겹쳐 쓸 수 있습니다.
* 인자에는 문자열이나 숫자 같은 고정된 값만 쓸 수 있습니다.
* 모르는 이름이거나, 아래에 붙을 정의가 없으면 에러입니다.

---

## 라이브러리 찾기

`:clib("sqlite3")`처럼 이름만 적으면 OS에 맞는 파일 이름으로 바꿔서 찾습니다. Windows는 `sqlite3.dll`, Linux는 `libsqlite3.so`, macOS는 `libsqlite3.dylib`입니다. 소스 파일이 있는 폴더를 먼저 보고, 없으면 OS가 라이브러리를 찾는 곳을 봅니다. macOS에서는 Homebrew로 설치한 것을 시스템에 있는 것보다 먼저 씁니다.

OS마다 이름이 다르면 후보를 여러 개 적습니다. 앞에서부터 하나씩 시도합니다.

```
@style: language-byeol verified
:clib("z", "zlib1")
def zlib
    :c("const char* zlibVersion(void)")
    getVersion() str

main() void
    print(zlib.getVersion())
```

byeol에서 쓰는 함수 이름은 C의 이름과 달라도 됩니다.

---

## 타입 대응

| C | byeol |
|---|---|
| `signed char`, `short`, `int` | `int` |
| `char`, `unsigned char` | `byte` |
| `unsigned int`, `long`, `long long` | `ctype.int64` |
| `unsigned long`, `unsigned long long`, `size_t` | `ctype.uint64` |
| `float` | `flt` |
| `double` | `ctype.float64` |
| `bool` | `bool` |
| `const char*`, `const wchar_t*` | `str` |
| C가 내용을 채우는 `char*` | `ctype.buf` |
| `int*`처럼 숫자를 가리키는 포인터 | `int[]` 같은 배열 |
| C가 문자열 주소를 채우는 `char**` | `ctype.ptr[]` |
| `void*`와 그 밖의 포인터 | `ctype.ptr` |

* 인자는 더 좁은 정수 타입을 써도 되지만, 반환 타입은 C의 값을 모두 담을 수 있어야 합니다.
* 넘긴 정수가 C 타입의 범위를 벗어나면 잘린 값을 넘기지 않고 에러가 납니다.
* 배열은 C에 복사해서 넘기고, 호출이 끝나면 바뀐 값을 다시 가져옵니다. `const`가 붙은 포인터는 넘기기만 합니다.
* `const void*`에는 `str`과 `ctype.buf`도 넘길 수 있습니다.
* `void*`에 배열을 넘기려면 `:c`에 `void*` 대신 `int*`처럼 실제 원소의 타입을 적습니다.
* 구조체의 필드와 콜백의 인자에 있는 `char*`, `char**`는 `ctype.ptr`로 적습니다. `toStr()`로 문자열을 읽고, `getPtr(0).toStr()`로 `char**`의 0번째를 읽습니다.
* `const char*`를 `str`로 받는 함수가 `NULL`을 반환하면 에러입니다. `NULL`이 올 수 있다면 `ctype.ptr`로 받고 `isNul()`로 확인합니다.
* `0.1` 같은 실수 상수는 32bit인 `flt`입니다. `double`의 정밀도가 필요하면 `"0.1" as ctype.float64`로 적습니다.
* `...`이 있는 함수는 뒤에 붙는 인자의 타입마다 byeol 함수를 하나씩 정의합니다. `:c`도 각각 적습니다.

### C가 채우는 인자

C가 값을 써 넣는 인자에는 공간을 미리 만들어서 넘깁니다. 숫자 하나를 받을 때도 원소가 하나인 배열을 넘깁니다.

```
@style: language-byeol verified
:clib("z", "zlib1")
def zlib
    :c("int compress(unsigned char* dest, unsigned long* destLen, const char* source, unsigned long sourceLen)")
    compress(dest ctype.buf, destLen ctype.uint64[], source str, sourceLen int) int

    :c("int uncompress(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long sourceLen)")
    uncompress(dest ctype.buf, destLen ctype.uint64[], source ctype.buf, sourceLen ctype.uint64) int

main() void
    packed := ctype.buf(100)
    packedLen := {100 as ctype.uint64}
    zlib.compress(packed, packedLen, "hello hello hello", 17)

    text := ctype.buf(100)
    textLen := {100 as ctype.uint64}
    zlib.uncompress(text, textLen, packed, packedLen[0])
    print(text.toStr() + "\n")
```

* `ctype.buf(100)`은 0으로 채운 100byte를, `ctype.buf("abc")`는 문자열을 담은 버퍼를 만듭니다. 크기는 `int`로 적습니다.
* `toStr()`은 문자열이 끝나는 곳까지, `toStr(3)`은 3byte를 읽습니다.
* 배열의 원소 타입은 정확히 같아야 합니다. `{100}`은 `int[]`이므로 `size_t*`에는 `{100 as ctype.uint64}`를 넘깁니다.

---

## 핸들

C 라이브러리는 내용을 알 수 없는 포인터를 건네주고, 다음 호출 때 돌려받는 경우가 많습니다. 이런 포인터를 핸들이라고 합니다. C의 타입 이름을 빈 객체에 붙여서 표현합니다.

```
@style: language-byeol verified
:clib("sqlite3")
def sqlite
    :c("typedef struct sqlite3 sqlite3")
    def db: ;

    :c("int sqlite3_open(const char* filename, sqlite3** ppDb)")
    open(filename str, handle db) int

    :c("int sqlite3_close(sqlite3* db)")
    close(handle db) int

main() void
    db := sqlite.db()
    if sqlite.open(":memory:", db) == 0
        print("opened\n")
        sqlite.close(db)
```

`sqlite3**`처럼 C가 핸들을 채워주는 인자에도 핸들을 그대로 넘깁니다. 종류가 다른 핸들을 넘기면 실행하기 전에 에러가 납니다.

핸들과 구조체에는 다음 함수가 자동으로 추가됩니다. 같은 이름을 직접 정의했다면 추가하지 않습니다.

| 함수 | 하는 일 |
|---|---|
| `isNul()` | 주소가 `NULL`인지 확인합니다 |
| `getPtr()` | 주소를 `ctype.ptr`로 돌려줍니다 |
| `setPtr(ptr)` | 다른 곳에서 얻은 주소를 가리키게 합니다. 구조체라면 그곳의 값을 읽습니다 |
| `sync()` | 구조체만. C 메모리의 값을 모두 다시 읽습니다. byeol에서 바꾸고 아직 넘기지 않은 값은 사라집니다 |
| `getSize()` | 구조체만. C에서의 크기를 byte로 돌려줍니다 |

---

## 구조체

구조체도 선언을 그대로 옮기고, 같은 이름과 순서로 프로퍼티를 적습니다.

```
@style: language-byeol verified
:clib("c")
def libc
    :c("typedef struct { int quot; int rem; } div_t")
    def divided
        quot int
        rem int

    :c("div_t div(int numer, int denom)")
    div(numer int, denom int) divided

main() void
    res := libc.div(17, 5)
    print("${res.quot} ${res.rem}\n")
```

* C의 필드 이름을 byeol에서 쓸 수 없다면(`next`, `in` 등) `:c` 안의 이름을 바꿔 적습니다. C는 필드의 순서와 타입만 보기 때문에 괜찮습니다.
* `:clib` 객체 안에 정의한 구조체를 필드로 쓸 때는 `pos := lib.vec()`처럼 바깥 객체의 이름을 함께 적습니다.
* 다른 구조체를 가리키는 포인터 필드는 `ctype.ptr`로 적습니다. `a.follow = b.getPtr()`로 연결하고, `c.setPtr(a.follow)`로 가리키는 구조체를 읽습니다. `getPtr()`를 부른 뒤에 `b`를 바꿨다면, `b.getPtr()`를 다시 불러야 C에 전달됩니다.
* 구조체를 값으로 주고받는 함수와 포인터로 주고받는 함수를 모두 같은 방법으로 씁니다.
* byeol에서 바꾼 프로퍼티는 그 구조체를 다음에 넘길 때 C에 전달됩니다. byeol이 만든 구조체를 포인터로 넘겼다면, C가 바꾸면 호출이 끝난 뒤 프로퍼티에 반영됩니다.
* C가 소유한 구조체를 포인터로 받았다면, C가 바꾼 값은 `sync()`를 불러야 보입니다. 이런 객체는 복사해도 같은 주소를 가리킵니다.

---

## 콜백

C가 byeol 함수를 부르게 하려면 콜백 타입을 먼저 정의합니다. 몸통이 없는 함수에 `:c`를 붙이면 됩니다.

```
@style: language-byeol verified
:clib("c")
def libc
    :c("typedef int (*compareFn)(const int* a, const int* b)")
    compare(a ctype.ptr, b ctype.ptr) int

    :c("void qsort(int* base, size_t count, size_t size, compareFn f)")
    sort(base int[], count int, size int, f compare) void

main() void
    nums := {30, 10, 20}
    libc.sort(nums, 3, 4, (a ctype.ptr, b ctype.ptr) int: a.getInt(0) - b.getInt(0))
    print("${nums[0]} ${nums[1]} ${nums[2]}\n")
```

* `a.getInt(0)`은 포인터가 가리키는 0번째 `int`를 읽습니다. `getByte`, `getInt64`, `getFlt`, `getFloat64`, `getPtr`, `toStr`도 있고, `setInt(0, 값)`처럼 쓰는 함수도 있습니다.
* 함수, 객체의 메소드, 람다를 모두 넘길 수 있습니다.
* `NULL`을 넘기고 싶으면 콜백 타입 자체(`compare`)를 넘깁니다.
* 콜백은 C 함수를 부른 스레드에서만 실행할 수 있습니다.
* 넘긴 콜백은 C가 언제까지 보관할지 알 수 없으므로 프로그램이 끝날 때까지 유지됩니다.

---

## 주의할 점

* `:c`에 적은 선언이 실제 헤더와 다르면 byeol도 알 수 없습니다. 헤더에서 복사해 오는 게 안전합니다.
* `str`의 `len()`은 글자 수입니다. C가 byte 길이를 원하면 `ctype.buf(s).len() - 1`을 넘깁니다. 1을 빼는 이유는 끝의 0도 세기 때문입니다.
* `{lib.make()}`처럼 배열 안에서 C 함수를 바로 부르지 마세요. `main()`이 시작되기 전에 한 번 더 불립니다. 결과를 변수에 담은 뒤 `{made}`로 적습니다.
* `signal()`처럼 언제 불릴지 모르는 콜백은 프로그램을 멈추게 하거나 종료시킬 수 있습니다.
* `union`, 비트필드, `#pragma pack`, `long double`은 지원하지 않습니다.
* C 라이브러리 안에서 잘못된 메모리에 접근하면 프로그램 전체가 종료될 수 있습니다.
* 웹 브라우저에서 실행하는 byeol은 C 라이브러리를 쓸 수 없습니다.
