# stela 모듈 - 경량 설정 언어 {#aj-architecture-stela}

@ref stela 모듈은 manifest나 옵션과 같은 특수 목적용 DSL(Domain Specific Language)입니다.
byeol의 문법을 빌려 왔지만 byeol의 subset은 아닙니다. 쓰기 쉬운 설정 언어가 목표라, byeol에 없는
표기도 둡니다. 버전 리터럴 `1.0.8`과 배열 안의 이름 없는 `def:`가 그 예입니다.
Composite 패턴을 사용하여 트리 구조로 설정 데이터를 표현하며, @ref core 모듈의 @ref by::node "node" 와 유사한 구조를 가집니다.

@ref stela 언어는 byeol 언어보다 덜 복잡하므로, <b>@ref core 모듈의 byeol 파서를 보기 전에 @ref stela 파서
코드를 먼저 살펴볼 것을 권장합니다</b>. 파서의 기본 구조와 동작 방식을 이해하는데 더 적합해요.

<b>stela 모듈의 주요 클래스:</b>

@startuml
package "Parser Package" {
    class "stelaParser" as stelaParser {
        - _scanner : stelaLowscanner*
        - _normalScan : normalScan*
        - _indentScan : indentScan*
        - _currentScan : stelaTokenScan*
        - _indents : smartDedent
        ---
        + parse(script) : stela&
        + parseFromFile(path) : stela&
        ---
        <b>Callback Functions:</b>
        + onIndent(cur, tok) : nint
        + onDedent(cur, tok) : nint
        + onBlock() : void
        + onStatement() : void
        + onExpression() : void
    }

    class "stelaLowscanner" as scanner {
        - _dispatcher : tokenDispatcher*
        - _parser : stelaParser*
        ---
        + yylex() : nint
        + getDispatcher() : tokenDispatcher&
    }

    class "stelaLowparser" as parser {
        - _parser : stelaParser*
        ---
        + yyparse() : nint
    }

    class "tokenDispatcher" as dispatcher {
        - _queue : deque<Token>
        ---
        + pushFront(tok) : void
        + pushBack(tok) : void
        + pop() : Token
        + isEmpty() : nbool
    }

    class "stelaTokenScan" as tokenScan <<abstract>> {
        + onScan(parser, ...) : nint
    }

    class "normalScan" as normalScan {
        + onScan(parser, ...) : nint
    }

    class "indentScan" as indentScan {
        + onScan(parser, ...) : nint
        ---
        - Calculate space count
        - Generate INDENT/DEDENT
    }

    class "stelaSmartDedent" as smartDedent {
        - _indents : vector<ncnt>
        ---
        + push(indent) : void
        + pop() : void
        + back() : ncnt
        + len() : ncnt
    }
}

package "AST Package" {
    class "stela" as stela {
        + sub(name) : stela&
        + put(child) : void
        + del(name) : void
        + asStr() : string
        + accept(info, visitor) : void
    }

    class "valStela" as valStela
    class "strStela" as strStela
    class "verStela" as verStela
    class "arrStela" as arrStela
    class "nulStela" as nulStela
}

package "Visitor Package" {
    class "stelaVisitor" as visitor {
        + work(root) : void
        + visit(info, it) : void
        + onVisit(info, it) : nbool
        + onTraverse(info, it) : void
        + onLeave(info, it) : void
    }

    class "stelaWriter" as writer {
        + write(root) : string
        + writeFile(root, path) : nbool
    }

    class "stelaVisitInfo" as visitInfo {
        + name : string
        + parent : stela*
        + index : nidx
        + len : ncnt
        + depth : nint
    }
}

writer --|> visitor
visitor ..> visitInfo : Hand to every callback
stela ..> visitor : accept()

stelaParser *-- scanner
stelaParser *-- smartDedent
stelaParser --> parser : Create
stelaParser o-- tokenScan : Switch strategy if needed
scanner *-- dispatcher
scanner --> parser : Deliver token

normalScan --|> tokenScan
indentScan --|> tokenScan

parser ..> stelaParser : Event Callback

stelaParser ..> stela : Create

valStela --|> stela
arrStela --|> stela
nulStela --|> stela
strStela --|> valStela
verStela --|> valStela

@enduml

---

## stela 언어의 기본 기능

@startuml
package "Result Hierarchy" {
    abstract class "stela" as stela {
        + sub(name) : stela&
        + put(child) : void
        + del(name) : void
        + asStr() : string
        + accept(info, visitor) : void
    }

    class "defStela" as defStela
    class "valStela" as valStela
    class "strStela" as strStela
    class "verStela" as verStela
    class "arrStela" as arrStela
    class "nulStela" as nulStela
}

stelaParser ..> defStela : Create

defStela --|> stela
valStela --|> stela
arrStela --|> stela
nulStela --|> stela
strStela --|> valStela
verStela --|> valStela

@enduml

### stela 클래스

@ref by::stela "stela" 클래스는 @ref stela 모듈의 가장 기본 단위가 되는 클래스로,
stela 코드를 파싱후 최종 결과를 나타냅니다.
다음의 기능을 제공합니다:

1. <b>타입 변환 API</b>: asInt(), asChar(), asStr(), asBool() 등 기본 타입으로 변환을 시도합니다.
2. <b>값이 있는 경우</b>: @ref by::valStela "valStela" 의 API가 실행되며, 적절한 값으로 변환됩니다. 예를들어 `verStela(22)`의
   경우 `asStr()`을 하면 `std::string("22")`가 반환됩니다.
3. <b>값이 없는 경우</b>: @ref by::nulStela "nulStela" 로 표현됩니다. 이 경우 어떠한 타입변환 시도에도 기본값(빈 문자열 혹은
   0)이 반환됩니다.
4. <b>버전 타입</b>: major, minor, patch 와 선택적인 revision 버전을 가지고 있으며, 범위로도 표현이 가능합니다.
5. <b>트리 구조</b>: @ref by::stela "stela" 는 또다른 @ref by::stela "stela" 를 자식으로 둘 수 있습니다. 각 @ref by::stela "stela" 객체마다 이름이 존재하므로,
   자식을 찾을 때는 이름으로 검색하거나 순회합니다. 주어진 이름에 맞는 자식이 없는 경우 @ref by::nulStela "nulStela" 가
   반환됩니다.

<b>사용 예제</b>

```
@style: language-cpp verified
const std::string script = R"SRC(
    def man
        dummy := 5
        name := "dark souls"
        ver := 1.0.8
)SRC";

tstr<stela> root = stelaParser().parse(script);
ASSERT_TRUE(root);

stela& man = root->sub("man");
stela& name = man["name"];
ASSERT_TRUE(name);

ASSERT_STREQ(name.asStr().c_str(), "dark souls");

verStela& ver = *man["ver"].cast<verStela>();
ASSERT_STREQ(ver.asStr().c_str(), "1.0.8");
ASSERT_EQ(ver.asMajor(), 1);
ASSERT_EQ(ver.asMinor(), 0);
ASSERT_EQ(ver.asPatch(), 8);
```

<b>트리를 다루는 API</b>

자식은 이름을 key로 담기며, 추가한 순서를 유지합니다. 이름으로 찾는 `sub(name)` 외에도
n번째 자식을 꺼내는 `sub(index)`, 자식 수를 세는 `len()`, 존재를 확인하는 `has(name)`,
그리고 직접 순회할 수 있는 `begin()`과 `end()`가 제공됩니다. 트리를 고칠 때는 `put()`과
`del()`을 씁니다.

여기서 주의할 점이 두 가지 있습니다. 먼저 `put()`은 자식이 스스로 가진 이름을 key로 삼기
때문에, 같은 이름의 자식이 이미 있으면 그 자리에서 <b>덮어씁니다</b>. 그리고 `sub(name)`은 찾지 못했을 때
@ref by::nulStela "nulStela" 를 돌려줄 뿐 트리에 빈 자식을 만들어 두지 않습니다. 조회가 트리를
바꾸지 않으므로 `has()`로 먼저 확인하지 않고 바로 `sub()`를 불러도 괜찮아요.

순회 순서는 자식을 추가한 순서이므로, 파서가 만든 트리는 원본 소스에 적힌 순서를 그대로
따릅니다.

```
@style: language-cpp verified
defStela root("root");
root.put(new strStela("byeol", "name"));
root.put(new numStela(3, "count"));

ASSERT_TRUE(root.has("name"));
ASSERT_EQ(root.len(), 2);
ASSERT_STREQ(root.sub("name").asStr().c_str(), "byeol");

// 같은 이름으로 put()하면 기존 자식을 덮어씁니다.
root.put(new numStela(7, "count"));
ASSERT_EQ(root.len(), 2);
ASSERT_EQ(root.sub("count").asInt(), 7);

// 없는 이름은 nulStela이며, 트리에 추가되지 않습니다.
ASSERT_FALSE(root.sub("nope").isExist());
ASSERT_EQ(root.len(), 2);

root.del("count");
ASSERT_EQ(root.len(), 1);
```

### nulStela 클래스 - Null Object 패턴

@ref by::nulStela "nulStela" 는 @ref by::stela "stela" 로 자식 객체를 가져올 때 보통 이름으로 가져오는데, 해당 이름을 가진 자식 객체가 없을
경우 대신 반환됩니다.

@ref by::nulStela "nulStela" 는 <b>null object 패턴</b>을 구현한 것으로, 해당 객체에 대해 값 변환을 요청할 경우 항상 해당
타입의 기본값이 반환됩니다. @ref by::stela "stela" 객체가 @ref by::nulStela "nulStela" 인지 확인하려면 `isExist()` 혹은
`operator bool()`이 false인지 확인하면 됩니다.

<b>사용 예제</b>

```
@style: language-cpp verified
stela& config = root->sub("config");
stela& device = config["device"];
stela& notExist = config["notExistKey"];  // nulStela 반환

// Null Object 패턴으로 안전하게 처리
if(notExist) {  // operator bool() - false 반환
    // 이 블록은 실행되지 않음
}

// 또는
if(!notExist.isExist()) {  // true
    std::cout << "Key does not exist" << std::endl;
}

// 값 변환 시도 - 기본값 반환
std::string str = notExist.asStr();  // "" (빈 문자열)
int val = notExist.asInt();          // 0
```

### valStela 클래스 - Scalar 값 표현

@ref by::valStela "valStela" 는 @ref by::nulStela "nulStela" 와 달리 int, float, string 등 <b>scalar 타입</b>을 가지고 있는 @ref by::stela "stela" 입니다.
내부적으로는 기본 문자열로 값을 가지고 있는 상태이며, `asInt()`와 같은 타입변환 요청에 따라서 적절한
타입으로 변경할 수 있습니다.

만약 타입변환에 실패한다면, 예외가 발생하니 주의하세요.

### strStela 클래스 - 문자열 값

@ref by::valStela "valStela" 를 상속만 하고 메서드는 추가하지 않는 타입입니다. 파서가 문자열
리터럴에만 이 타입을 붙여 두면, @ref by::stelaWriter "stelaWriter" 가 소스로 되쓸 때 `count := 3`
과 달리 `name := "byeol"` 만 큰따옴표로 감쌀 수 있습니다. 값 접근은 부모 인터페이스를 그대로
쓰면 됩니다.

### verStela 클래스 - 버전 타입

@ref by::verStela "verStela" 는 @ref by::valStela "valStela" 와 비슷하게 <b>version</b>이라는 타입의 값을 가지고 있는 @ref by::stela "stela" 입니다.

<b>version 타입</b>

version 타입은 byeol에는 없고 stela에만 있는 표기입니다. version
타입은 `major.minor.patch`에 선택적인 네 번째 자리 `revision`을 더한 형태이며, 범위 표현 또한 가능한 타입입니다.

`revision`은 같은 상위 버전을 다시 낸 횟수를 세며, 위쪽 자리가 하나라도 움직이면 0으로
돌아갑니다. `1.2.3.0`, `1.2.3.1`, 그 다음은 `1.2.4.0`입니다. .NET의
`major.minor.build.revision`과 Debian의 `upstream_version-debian_revision`이 같은 의미로
쓰는 이름입니다. semver에는 네 번째 자리가 아예 없고, 그 `+build` 메타데이터는 규격상
버전 비교에서 <b>무시되어야</b> 하므로 여기에 쓸 수 없습니다 — revision은 비교에
참여해야 하니까요.

세 자리가 일반적인 경우라 세 자리로 다시 쓰입니다. `verStela("1.2")`는 `"1.2.0"`으로
채워지지만, 없는 네 번째 자리는 없는 채로 남습니다. `asRevision()`이 이를 0으로 읽고,
비교 연산자는 `1.2.3`과 `1.2.3.0`을 같은 버전으로 봅니다.

<b>사용 예제</b>

```
@style: language-cpp verified
const std::string script = R"SRC(
    def package
        name := "mylib"
        version := 2.1.5
        minVersion := 1.0.0
        maxVersion := 3.0.0
)SRC";

tstr<stela> root = stelaParser().parse(script);
ASSERT_TRUE(root);

stela& pkg = root->sub("package");

// 버전 정보 추출
verStela& ver = *pkg["version"].cast<verStela>();
ASSERT_EQ(ver.asMajor(), 2);
ASSERT_EQ(ver.asMinor(), 1);
ASSERT_EQ(ver.asPatch(), 5);
ASSERT_STREQ(ver.asStr().c_str(), "2.1.5");

// 버전 범위 체크. 비교 연산자가 모두 정의되어 있습니다.
verStela& minVer = *pkg["minVersion"].cast<verStela>();
verStela& maxVer = *pkg["maxVersion"].cast<verStela>();
ASSERT_TRUE(minVer <= ver);
ASSERT_TRUE(ver <= maxVer);
```

### arrStela 클래스 - 배열

원소를 순서대로 담는 @ref by::stela "stela" 로, 소스에서는 중괄호로 표현합니다.

```
@style: language-byeol verified
deps := {10, 20, 30}
empty := {}
```

이 역시 메서드를 추가하지 않습니다. 원소는 평범한 자식이라 `sub(index)`나 `len()`, 순회 같은
@ref by::stela "stela" 인터페이스를 그대로 씁니다.

```
@style: language-cpp verified
tstr<stela> root = stelaParser().parse("deps := {10, 20, 30}\n");
ASSERT_TRUE(root);

stela& deps = root->sub("deps");
ASSERT_TRUE(deps.cast<arrStela>() != nullptr);
ASSERT_EQ(deps.len(), 3);

ASSERT_EQ(deps.sub(0).asInt(), 10);
ASSERT_EQ(deps.sub(2).asInt(), 30);

for(ncnt n = 0; n < deps.len(); ++n)
    ASSERT_EQ(deps.sub(n).asInt(), (n + 1) * 10);
```

원소는 이름 없이 파싱되므로, 파서가 `"0"`, `"1"`처럼 인덱스를 이름으로 붙입니다.

마지막 원소 뒤에 쉼표를 두어도 됩니다. 원소가 많아 여러 줄로 나눌 때, 닫는 중괄호를 따로 한 줄에
둘 수 있습니다. 쉼표 없이 `}`만 다음 줄로 내리면 오류입니다.

```
@style: language-byeol verified
deps := {
    10, 20,
    30,
}
```

<b>이름 없는 def</b>

객체의 배열이 필요하면 배열 안에 `def:`를 씁니다. `def:`가 새 객체를 열고, 그 뒤에 쉼표로 이어지는
`이름 := 값`은 바로 앞 `def:`의 필드가 됩니다. 그 밖의 원소는 평소처럼 배열의 원소입니다.

```
@style: language-byeol verified
mirrors := {def: os := "linux", url := "a.zip", def: os := "win", url := "b.zip"}
```

위 배열은 원소가 2개이며, 각 원소는 `os`와 `url`을 가진 @ref by::defStela "defStela" 입니다.
`def:`만 쓰면 빈 객체이고, 필드의 값으로 배열을 두어 다시 `def:`를 중첩할 수도 있습니다.

```
@style: language-cpp verified
tstr<stela> root = stelaParser().parse(
    "mirrors := {def: os := \"linux\", url := \"a.zip\", def: os := \"win\", url := \"b.zip\"}\n");
ASSERT_TRUE(root);

stela& mirrors = root->sub("mirrors");
ASSERT_EQ(mirrors.len(), 2);
ASSERT_STREQ(mirrors.sub(1).sub("os").asStr().c_str(), "win");
```

이름 없는 def는 배열의 원소로만 쓸 수 있습니다. 다른 곳에서는 이름이 없으면 찾을 방법이 없기
때문입니다.

`def:` 안에는 이름 있는 def도 한 줄로 둘 수 있습니다. 그 뒤의 필드는 dangling else처럼 가장
가까운 def에 붙습니다. 배열 밖의 한 줄 def(`def pos: x := 1, def inner: y := 2, z := 3`)와 같은
규칙입니다.

```
@style: language-byeol verified
objs := {def: a := 1, def inner: y := 2, z := 3, def: b := 4}
```

여기서 `z`는 `inner`의 필드입니다. 바깥 `def:`에 두려면 `:` 대신 개행과 들여쓰기로 씁니다.
들여쓰기 형식은 블록이 끝나는 곳이 분명하고, 블록이 끝나면 원소도 끝나므로 다음 원소 앞에
쉼표가 없어도 됩니다.

```
@style: language-byeol verified
objs := {
    def
        a := 1
        def inner
            y := 2
        z := 3
    def
        b := 4
}
```

@ref by::stelaWriter "stelaWriter" 는 한 줄로 쓸 수 있는 배열은 한 줄로, 그렇지 않은 원소가
있으면 위처럼 원소마다 한 줄씩 씁니다.

<b>한 줄 def의 구분자</b>

이름 있는 def를 한 줄로 쓸 때도 필드는 쉼표로 구분합니다. 배열과 같은 기호를 쓰도록 맞춘 것으로,
세미콜론은 쓰지 않습니다.

```
@style: language-byeol verified
def pos: x := 1, y := 2
```

---

## stela 파서 구조

@startuml
package "Parser Layer" {
    class "stelaParser" as stelaParser {
        - _scanner : stelaLowscanner*
        - _normalScan : normalScan*
        - _indentScan : indentScan*
        - _currentScan : stelaTokenScan*
        - _indents : smartDedent
        ---
        + parse(script) : stela&
        + parseFromFile(path) : stela&
        ---
        <b>Callback Functions:</b>
        + onIndent(cur, tok) : nint
        + onDedent(cur, tok) : nint
        + onBlock() : void
        + onStatement() : void
        + onExpression() : void
    }

    class "stelaLowscanner" as scanner {
        - _dispatcher : tokenDispatcher*
        - _parser : stelaParser*
        ---
        + yylex() : nint
        + getDispatcher() : tokenDispatcher&
    }

    class "stelaLowparser" as parser {
        - _parser : stelaParser*
        ---
        + yyparse() : nint
    }

    class "tokenDispatcher" as dispatcher {
        - _queue : deque<Token>
        ---
        + pushFront(tok) : void
        + pushBack(tok) : void
        + pop() : Token
        + isEmpty() : nbool
    }

    class "stelaTokenScan" as tokenScan <<abstract>> {
        + onScan(parser, ...) : nint
    }

    class "normalScan" as normalScan {
        + onScan(parser, ...) : nint
    }

    class "indentScan" as indentScan {
        + onScan(parser, ...) : nint
        ---
        - Calculate space count
        - Generate INDENT/DEDENT
    }

    class "stelaSmartDedent" as smartDedent {
        - _indents : vector<ncnt>
        ---
        + push(indent) : void
        + pop() : void
        + back() : ncnt
        + len() : ncnt
    }

    note top of stelaParser
      <b>Event-driven Design:</b>
      On rule match in lowparser
      Event callback via 'onFunc()'
    end note

    note right of scanner
      <b>Flex-based:</b>
      Token scanning with Regex
    end note

    note bottom of dispatcher
      <b>Queue-based Token Buffer:</b>
      - Return token directly bypassing lexer
      - Can add multiple tokens sequentially
    end note

    note left of tokenScan
      <b>Strategy Pattern:</b>
      Runtime scan strategy switch

      normalScan: Ignore spaces
      indentScan: Count spaces
    end note

    note right of smartDedent
      <b>Scope Management:</b>
      Indentation of each scope
      Manage levels as stack
    end note
}

stelaParser *-- scanner
stelaParser *-- smartDedent
stelaParser --> parser : Create
stelaParser o-- tokenScan : Switch strategy if needed
scanner *-- dispatcher
scanner --> parser : Deliver token

normalScan --|> tokenScan
indentScan --|> tokenScan

parser ..> stelaParser : Event Callback
@enduml

### stelaParser 클래스 - 파싱 진입점

@ref by::stelaParser "stelaParser" 클래스는 stela 파싱 컴포넌트의 진입점 역할을 합니다. `parse()` 나 `parseFromFile()`을
통해서 스크립트를 지정하면 파싱된 결과가 @ref by::stela "stela" 구조로 반환됩니다.

<b>byeol 파서와 유사한 구조</b>

@ref stela 언어 자체가 byeol의 특화된 언어이므로 파서 또한 byeol 언어의 파서를 기반으로 하고 있습니다.
byeol 파서 대비 덜 복잡하여 파서의 기본 동작을 이해하기 좋습니다.

<b>scanner - bison - stelaParser 구조</b>

Flex/Bison 기반의 파서를 구현하고 있으며, flex는 lowscanner로, bison은 lowparser로 각각 명명합니다. 이
lowlevel scanner, parser는 parser 컴포넌트 안에만 존재하는 것으로 외부에서는 일절 노출 되지 않습니다.

@ref by::stelaParser::parse() "parse()" 가 실행되면 lowscanner를 실행시키고, lowscanner는 토큰을 뜯어서 lowparser에게
넘기고, lowparser는 받은 토큰에 대해 rule이 match 되면 그 이벤트를 다시 @ref by::stelaParser "stelaParser" 에게 넘깁니다.

@ref by::stelaParser "stelaParser" 의 <b>`on`으로 시작하는 함수들</b>은 그러한 이벤트를 handling 하는 Callback 함수로,
실제로 어떻게 stela를 생성해서 AST를 구축하는지를 정의합니다.

---

## Indentation 처리

### indentation rule

stela 언어는 byeol 언어와 마찬가지로 <b>offside rule</b>을 적용하므로, indentation에 매우 민감합니다.
일반적인 언어와 달리, 개행직후로 몇개의 공백이 있는가를 count 할 수 있어야 하며, indentation이
확정되어 해당 코드라인이 어느 scope에 속한 것인지가 확정되면 이후로는 공백을 무시해야 합니다.

다음 byeol 언어의 예제를 보고, 이 문제에 대해 더 생각해봅시다:

```
@style: language-byeol verified
def A
    foo(val int) void
        if val > 0
          if val < 5
                  print("0 < val < 5")
        print("end of func")  // 이 라인의 indentation 판단이 중요
```

파서가 `print("0 < val < 5")`를 파싱하고 나서 다음 줄인 `print("end of func")`를 파싱할때 앞에
공백이 몇개 있는지 세야 합니다. 그리고 지금까지 각 scope별 공백 갯수와 비교해서 해당 코드라인이 어느
scope에 속한 것인지를 판단해야 합니다.

위 예제를 보면, 우리는 직관적으로 `print("end of func")`이 `if val > 0`과 같은 공백을 갖고 있다는
점에서, foo() 본문 바로 안에 속한 코드라는 걸 알 수 있습니다.

그렇다는 건, 이 시점에서 `if val > 0` 안쪽의 scope와 `if val < 5` 안쪽의 scope 2개 모두 종료되었으므로
lowscanner는 lowparser가 `print("end of func")`를 인식하기 전에 scope의 종료를 의미하는 <b>`DEDENT`
토큰을 2개 먼저 인식</b> 할 수 있도록 만들어야 합니다.

이를 해결하기 위해서 @ref by::stelaSmartDedent "stelaSmartDedent" 는 현재 scope
당 몇 개의 indentation space를 가지고 있는지 배열로 관리합니다.
예를들어 다음의 stela 코드를 파싱한다고 해봐요:

```
@style: language-byeol verified
def config
    def device
      name := "my device"
      // 현재 파싱 위치
```

만약 마지막 위치에서 파서가 파싱중일때, stelaSmartDedent 객체는
> [0, 4, 6]

으로 배열 값이 할당되어 있게됩니다. 각각은 가장 외곽 scope부터 몇 번의 공백으로 구분되고
있는지를 나타냅니다. 즉 가장 바깥의 scope의 공백의 수는 0 이 되며, 가장 안쪽의 scope인
device의 객체 scope의 필요한 공백의 수는
> smartDedent[smartDedent.len() - 1] = 6

으로 개행 직후 6개의 공백이 나와야 한다는 걸 의미합니다.

### tokenDispatcher

flex는 yyin 이라는 별도로 지정된 stream을 통해서 글자를 가져와 token으로 정의합니다.
파싱 도중에 문자를 추가 꽤 빈번하게 발생하며, 이때 보통은 unput()을 사용합니다.

```
@style: language-cpp verified
// this is flex file.
\} {
    ...
    unput('"');
    unput('+'); // inputStream = + "
    unput('r');
    unput('t');
    unput('s');
    unput(' '); // inputStream = str + "
    unput('s');
    unput('a'); // inputStream = as str + "
    return ')';
}
```

위의 예제에서 `}` 토큰을 scan시, `)`가 parser로 전달되며, lowscanner의 input stream에는
`as str +` 가 맨 앞에 추가됩니다.
`unput()`은 stream의 가장 앞에 문자를 넣기 때문에 역순으로 unput을 하고 있다는
점을 주의깊게 보세요.

이처럼 기본적으로 unput을 사용하나, 여러개를 unput 하거나 뒤가 아니라 앞에 push 하는 경우 등에
유연하게 대응하기 위해, stelaLowscanner는 내부적으로 @ref by::stelaTokenDispatcher "stelaTokenDispatcher" 를 사용합니다.
이는 내부적으로 Queue를 사용하여 토큰들을 버퍼링하고 순차적으로 전달합니다.

<b>unput()과 tokenDispatcher의 차이점</b>

`unput()`과 @ref by::tokenDispatcher "tokenDispatcher" 는 <b>근본적으로 다른 동작 방식</b>을 가지고 있습니다.
`unput()`은 <b>스트림 자체에 문자를 추가</b>하는 반면, @ref by::tokenDispatcher "tokenDispatcher" 는 <b>렉서를 건너뛰고
이미 결정된 토큰을 강제로 반환</b>합니다.

이 차이는 매우 중요한데요, `unput()`은 문자 단위로 작동하여 렉서가 다시 토큰을 분석하게 하지만,
@ref by::tokenDispatcher "tokenDispatcher" 는 토큰 단위로 작동하여 렉서의 분석 과정을 완전히 우회하거든요.
예시를 한번 보죠.

```
@style: language-cpp verified
auto& disp = PS.getDispatcher();

// 개별 문자를 토큰으로 추가
disp.add('n');
disp.add('a');
disp.add('m');
disp.add('e');
```

위 코드가 `unput('e'); unput('m'); unput('a'); unput('n');`과 <b>전혀 다르게 동작</b>합니다.
`unput()`을 사용하면 렉서가 스트림에서 "name"이라는 문자열을 읽고 이를 `STRVAL` 토큰 하나로 인식합니다.
하지만 @ref by::tokenDispatcher "tokenDispatcher" 를 사용하면 `'n'`, `'a'`, `'m'`, `'e'` 토큰을 개별적으로 파서에
반환하게 되며, 이는 파싱 오류를 일으킵니다.

<b>주의사항: dispatcher 사용 후 반드시 토큰을 리턴해야 합니다</b>

@ref by::tokenDispatcher "tokenDispatcher" 를 사용할 때는 flex rule 안에서 <b>반드시 토큰을 리턴</b>해야 합니다.
토큰을 리턴하지 않으면 dispatcher가 동작하지 않습니다. 이는 flex의 구현 방식 때문입니다:

```
@style: language-cpp verified
// ❌ 잘못된 사용 - dispatcher가 동작하지 않음
yourRule {
    PS.getDispatcher().add('+');
    // 토큰을 리턴하지 않았으므로 dispatcher가 트리거되지 않음
}

// ✅ 올바른 사용 - dispatcher가 정상 동작
yourSecondRule {
    PS.getDispatcher().add('+');
    return STRVAL; // 토큰을 리턴하면 다음 토큰으로 '+'가 반환됨
}
```

### stelaTokenScan 클래스 - 스캔 모드 전략

@ref by::stelaParser "stelaParser" 는 indentation을 정밀하게 측정하기 위해서 <b>scan mode를 동적으로 변경</b>해야 합니다.
tokenScan은 그러한 스캔 모드 전략 1개를 담당하며, Strategy 패턴을 사용하여 런타임에 스캔 알고리즘을 교체할 수 있습니다.

<b>tokenScan의 동적 전환</b>

앞서서 indentation을 탐지하는 게 얼마나 중요한지 설명했습니다. 정확한 공백의 갯수를 셈해야 하기 때문에
`normalScan`과 `indentScan` 2개의 scan 객체를 전환해가며 사용합니다. 이는 Strategy 패턴의 전형적인 사용 예로,
상황에 따라 다른 스캔 전략을 선택합니다.

개행이 탐지되면 indentScan으로 교체해서 정확하게 공백을 count해서 scope를 결정하고, 이후에는
normalScan으로 교체해서 평상시처럼 공백을 다 무시합니다.

<b>indentation 검사</b>


<b>명령 token</b>

token 중에는 `SCAN_AGAIN`, `SCAN_EXIT` 등 scanner나 parser에 명령을 주는 토큰들이 존재합니다.
이러한 토큰들은 일반적인 데이터 토큰과 달리, 토큰 자체가 특정 동작을 수행하도록 지시하는 명령 역할을 합니다.
자세한 내용은 @ref by::stelaParser "stelaParser" 의 zztokenType enum을 참조하세요.

<b>isBypass</b>

IndentScan의 경우 대부분의 token을 무시하며 오직 공백이 몇개인지 갯수를 세는 데 집중합니다.
그리고 indentation이 가장 최근 scope의 indentation과 차이가 발생한 경우 DEDENT 혹은
INDENT token을 dispatcher에 추가합니다.

하지만 이전 라인에서 여러 token을 push 해둔 상황이라면 내부적으로 bypass 모드로 동작합니다.
이때는 indentation 갯수를 세는 동작을 skip 하고 넣어둔 token을 그대로 읽어서 반환합니다.

<b>tokenScan 사용 예제</b>

```
@style: language-cpp verified
// tokenScan의 사용법과 교체되는 방식을 보여주기 위한 예제입니다.
// 실제 코드와는 아주 다릅니다.
class stelaParser {
    normalScan* _normalScan;
    indentScan* _indentScan;
    stelaTokenScan* _currentScan;

public:
    int getNextToken() {
        // 현재 스캔 모드에서 토큰 읽기
        return _currentScan->onScan();
    }
};

nint indentScan::onScan(parser& ps, .....) {
    // indentScan도 마찬가지로 공백을 무시한다.
    // 즉 여기에 온 tok 값은 개행후 가장 먼저 발견된 공백이 아닌 token이라는 뜻이다.
    nint tok = super::onScan(ps.....);

    // 공백 계산은 뒤에서 할 것이다. 일단은 scan을 일반모드로 교체한다.
    ps.setScan<normalScan>();

    ncnt cur = loc->start.col; // 현재 token의 column이 공백의 갯수가 된다.
    std::vector<ncnt>& ind = ps.getIndents();
    ncnt prev = ind.back(); // 가장 최근의 indentation level

    if(cur > prev) return ps.onIndent(cur, tok);
    else if(cur < prev) return ps.onDedent(cur, tok);

    return tok;
}

```

### stelaSmartDedent 클래스 - Scope 관리

offside-rule에 의해 byeol은 개행이 있는지 여부가 매우 중요하다고 말씀드렸죠.
byeol은 표현식 기반 문법을 가지고 있기 때문에 `for`나 `if` 문이 함수 인자로
오는 것도 가능해야 합니다.
이때 사용자는 간단하게 사용하기 위해 보통은 `:`을 사용하는 inline block 문법을 사용하게 되는데,
위의 3가지가 한번에 적용되기 시작하면 예외사항이 나오기 마련이죠.

```
@style: language-byeol verified
onEvent(e event) void
foo(listener onEvent, e event) void
    e.process()
    listener(e)

main() void
    boo() void: print("") # 1) 이렇게 inline block을 만드는 건 아무런 문제가 없습니다.

    foo((e) void
        onAfterRender()
    , RENDER_UI) # 2) 이렇게 lambda를 써도 문제가 없습니다만,

    foo((e) void: onAfterRender(), RENDER_UI)
    # 3) 위처럼 inline block과 람다를 한줄에 쓰면 문제가 됩니다.
    # 왜 문제일까요?
```

함수 뒤에는 블록문이 옵니다. 블록문은 `<표현식> <개행>` 이 매치되면 구문으로 인식되고
이러한 구문들만 블록문에 들어올 수 있습니다.
1번의 경우처럼 inline block을 쓸 때도 뒤에 <개행>이 온다는 점은 유지되어야 합니다.
하지만 3번을 보세요. inline block 뒤에 콤마가 나오는데, 이 경우 inline block의 <개행>은
없습니다.
그렇다고 단순히 `inline block은 개행이 있을 수도 있고 없을 수도 있다` 라고 규칙을
정해버리면 모호한 경우가 너무 많이 생깁니다.

그래서 @ref by::stelaSmartDedent "stelaSmartDedent" 가 나옵니다. 위와 같이 inline block을 블록을 사용하되, 콤마로 끝나는
경우는 개행을 추가해주는 아주 단순하지만 parser의 rule의 난이도를 낮추는 역할을 합니다.

---

## Visitor와 직렬화

파싱이 끝난 @ref by::stela "stela" 트리를 훑으며 소스로 되쓰거나 원하는 노드를 모으는 일은
@ref by::stelaVisitor "stelaVisitor" 가 맡습니다. byeol @ref core 모듈의 visitor를 축소한 것이라
구조가 거의 같으니, 이쪽을 먼저 읽고 core를 보면 이해하기 쉽습니다.

### stelaVisitor 클래스 - 트리 순회

@startuml
participant "stelaVisitor" as visitor
participant "stela" as node
participant "child" as child

visitor -> node : accept(info, visitor)
activate node
node -> visitor : visit(info, *this)
deactivate node

activate visitor

note right of visitor
  <b>1) onVisit</b>
  노드를 살펴본다.
  false를 반환하면
  그 아래로 내려가지 않는다.
end note

visitor -> visitor : onVisit(info, it)

note right of visitor
  <b>2) onTraverse</b>
  자식으로 내려간다.
  기본 구현은 자식 map을 순회한다.
end note

visitor -> visitor : onTraverse(info, it)
visitor -> child : accept(childInfo, visitor)
activate child
child -> visitor : visit(childInfo, *this)
deactivate child

note right of visitor
  <b>3) onLeave</b>
  자식까지 모두 끝난 뒤 불린다.
end note

visitor -> visitor : onLeave(info, it)
deactivate visitor

@enduml

한 번의 방문은 위 그림처럼 <b>세 단계</b>로 나뉩니다. `onVisit()`에서 노드를 살펴보고, 여기서
`false`를 반환하면 그 아래 서브트리는 통째로 건너뜁니다. `true`라면 `onTraverse()`가 자식으로
내려가고, 마지막으로 `onLeave()`가 불립니다. 순회 방식을 통째로 바꾸고 싶다면 `onTraverse()`를
재정의합니다.

`onVisit()`과 `onLeave()`는 <b>타입별 오버로드</b>를 갖습니다. `onVisit(..., strStela&)`처럼
관심 있는 타입만 재정의하면 되고, 재정의하지 않은 타입은 `super` 오버로드로 자동으로 넘어갑니다.
결국 아무것도 재정의하지 않으면 모든 노드가 `onVisit(..., stela&)`로 모입니다.

트리 순회는 `work()`로 시작합니다.

```
@style: language-cpp verified
class nameCollector: public stelaVisitor {
    BY(CLASS(nameCollector, stelaVisitor))

public:
    // 문자열 값을 가진 노드의 이름만 모읍니다.
    nbool onVisit(const stelaVisitInfo& i, strStela& it) override {
        names.push_back(it.getName());
        return true;
    }

public:
    std::vector<std::string> names;
};
BY_DEF_ME(nameCollector)

// ...

tstr<stela> root = stelaParser().parse("a := \"x\"\nb := 1\nc := \"y\"\n");
ASSERT_TRUE(root);

nameCollector collector;
collector.work(*root);

// b는 strStela가 아니므로 걸리지 않습니다.
ASSERT_EQ(collector.names.size(), 2);
ASSERT_STREQ(collector.names[0].c_str(), "a");
ASSERT_STREQ(collector.names[1].c_str(), "c");
```

### accept와 VISIT 매크로

visitor가 노드의 실제 타입에 맞는 오버로드를 고르도록, 각 하위 타입은 `accept()`에서
`v.visit(i, *this)`를 부릅니다(double dispatch). 이 한 줄은 타입마다 같아서 헤더의 `VISIT()`,
구현의 `DEF_VISIT()` 매크로로 처리합니다.

그래서 <b>새 하위 타입을 추가할 때는 세 곳을 손봐야 합니다</b>. `visitor/visitee.inl`에 `X(T)`를
등록하고, 헤더에 `VISIT()`, 구현에 `DEF_VISIT()`을 넣으면 됩니다.

### stelaVisitInfo 클래스 - 순회 문맥

모든 콜백의 첫 인자로, 지금 노드가 트리의 어디쯤인지 알려줍니다. 이름(`name`), 부모(`parent`),
형제 중 위치(`index`)와 형제 수(`len`), 루트로부터의 깊이(`depth`)를 담습니다.

### stelaWriter 클래스

@ref by::stelaWriter "stelaWriter" 는 @ref by::stelaVisitor "stelaVisitor" 를 상속해, 트리를
순회하며 stela 소스 텍스트로 다시 써 주는 클래스입니다. `write()`는 결과를 문자열로 돌려주고,
`writeFile()`은 곧바로 파일에 씁니다.

```
@style: language-cpp verified
const std::string src = R"SRC(def pack
    name := "byeol"
    ver := 0.1.7
    deps := {1, 2, 3}
)SRC";

tstr<stela> root = stelaParser().parse(src);
ASSERT_TRUE(root);

// 트리를 고친 뒤 다시 쓸 수 있습니다.
root->sub("pack").put(new strStela("kniz", "author"));

std::string out = stelaWriter().write(*root);
ASSERT_TRUE(stelaWriter().writeFile(*root, "manifest.stela"));
```

writer는 주석과 자식의 순서를 유지하지만, 원본을 글자 그대로 복원하지는 않습니다. 공백은
정리되고 버전은 네 자리로 씁니다. 나중에 추가한 `author`는 맨 끝에 옵니다.

```
@style: language-txt verified
def pack
    name := "byeol"
    ver := 0.1.7.0
    deps := {1, 2, 3}
    author := "kniz"
```

---

## 정리하기

그럼, 이번에도 마찬가지로 각 클래스/컴포넌트 간의 흐름을 정리하겠습니다.

@startuml
participant "stelaParser" as parser
participant "normalScan" as normalScan
participant "indentScan" as indentScan
participant "tokenDispatcher" as dispatcher
participant "smartDedent" as smartDedent

note over parser
  <b>Initial State:</b>
  currentScan = normalScan
  indents = [0]
end note

== NormalScan ==

parser -> normalScan : onScan()
activate normalScan

note right of normalScan
  <b>normalScan Strategy:</b>
  Ignore spaces,
  Process only normal tokens
end note

normalScan -> normalScan : Token Scan
normalScan --> parser : STRVAL "config"
deactivate normalScan

parser -> parser : Token Processing

== normalScan: On Newline Detection ==

parser -> normalScan : onScan()
activate normalScan

normalScan -> normalScan : Detect newline character ('\\n')

note right of normalScan
  <b>Newline Detection:</b>
  Need precise indentation measurement of next line.

  Switch normalScan → indentScan
end note

normalScan -> parser : setScan<indentScan>()
parser -> parser : currentScan = indentScan

normalScan --> parser : NEWLINE
deactivate normalScan

== indentScan ==

parser -> indentScan : onScan()
activate indentScan

note right of indentScan
  <b>indentScan Strategy:</b>
  Measure column to first non-space
  token after newline
  Space count = column position
end note

indentScan -> indentScan : Scan skipping spaces
note right of indentScan
  "         def device"
  ^^^^
  4 spaces detected
end note

indentScan -> indentScan : Found first non-space token
note right of indentScan
  tok = DEF
  col = 4 (current column)
end note

note right of indentScan: Compare indentation level

indentScan -> smartDedent : back()
activate smartDedent

note right of smartDedent
  Current indents = [0]
  prev = 0
end note

smartDedent --> indentScan : prev = 0
deactivate smartDedent

indentScan -> indentScan : Compare cur vs prev
note right of indentScan
  cur (4) > prev (0)
  → Need INDENT
end note

note right of indentScan: Create INDENT

indentScan -> parser : onIndent(cur=4, tok=DEF)
activate parser

parser -> smartDedent : push(4)
activate smartDedent

note right of smartDedent
  indents = [0, 4]
  Start new scope
end note

smartDedent --> parser : void
deactivate smartDedent

parser -> dispatcher : pushFront(DEF)
activate dispatcher

note right of dispatcher
  Buffer current token to
  dispatcher and return later
end note

dispatcher --> parser : void
deactivate dispatcher

parser --> indentScan : return INDENT
deactivate parser

note right of indentScan
  <b>Mode Switch:</b>
  Indentation measurement complete
  Return to normalScan
end note

indentScan -> parser : setScan<normalScan>()
parser -> parser : currentScan = normalScan

indentScan --> parser : INDENT
deactivate indentScan

parser -> parser : Process INDENT token

== normalScan: Returned ==

parser -> normalScan : onScan()
activate normalScan

normalScan -> dispatcher : isEmpty()?
activate dispatcher
dispatcher --> normalScan : false
deactivate dispatcher

normalScan -> dispatcher : pop()
activate dispatcher
dispatcher --> normalScan : DEF
deactivate dispatcher

normalScan --> parser : DEF
deactivate normalScan

parser -> parser : Process DEF token

@enduml

---

<b>다음 문서</b>: @ref ak-architecture-core
