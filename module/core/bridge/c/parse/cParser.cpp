#include "core/bridge/c/parse/cParser.hpp"
#include "core/bridge/c/cNames.hpp"
#include "core/bridge/c/type/cArrType.hpp"
#include "core/bridge/c/type/cFuncType.hpp"
#include "core/bridge/c/type/cNamedType.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/bridge/c/type/cStructType.hpp"
#include "core/bridge/c/type/cVoidType.hpp"
#include <set>

namespace by {

    BY(DEF_ME(cParser))

    namespace {
        constexpr nint MAX_DEPTH = 64;
        constexpr long MAX_ARR_LEN = 1 << 20;

        nbool _isWordOfNumber(const std::string& it) {
            static const std::set<std::string> inner = {"signed", "__signed__", "unsigned", "short", "long", "int",
                "char", "float", "double"};
            return inner.count(it) > 0;
        }

        /** @return the name which @ref cNames knows. order of words is free in C, like `long unsigned int`.
         *          empty if words can't be together. */
        std::string _normalize(const std::multiset<std::string>& words) {
            auto count = [&](const nchar* it) {
                return words.count(it);
            };
            size_t longs = count("long"), shorts = count("short"), ints = count("int");
            size_t uns = count("unsigned"), sign = count("signed") + count("__signed__");
            size_t signs = uns + sign;
            WHEN(signs > 1 || ints > 1 || longs > 2 || shorts > 1 || (longs && shorts)) .ret("");

            const nchar* others[] = {"char", "float", "double"};
            for(const nchar* e: others) {
                if(!count(e)) continue;
                size_t rest = words.size() - 1;
                WHEN(rest == 0) .ret(e);
                WHEN(std::string(e) == "char" && rest == signs) .ret(uns ? "unsigned char" : "signed char");
                WHEN(std::string(e) == "double" && rest == 1 && longs == 1) .ret("long double");
                return "";
            }

            std::string ret = shorts ? "short" : longs == 2 ? "long long" : longs ? "long" : "int";
            return (uns ? "unsigned " : "") + ret;
        }
    } // namespace

    me::cParser(const std::string& src): _tokens(cLexer::lex(src)), _now(0), _depth(0) {}

    cDecls me::parse() {
        cDecls ret;
        if(_get().type == cToken::END) _fail("nothing is declared");
        while(_err.empty() && _get().type != cToken::END)
            _parseDecl(ret);
        WHEN(!_err.empty()) .ret(cDecls());
        return ret;
    }

    const std::string& me::getErr() const { return _err; }

    nbool me::_parseDecl(cDecls& to) {
        WHEN(_take("static")) .ret(_fail("a static function isn't in the library"));
        WHEN(_get().is("#")) .ret(_fail("the preprocessor doesn't run here. write only declarations"));
        nbool isTypedef = _take("typedef");
        nbool isConst = false;
        tstr<cType> base = _parseBase(isConst) OR.ret(false);
        nbool isOnlyType = _get().is(";") || _get().type == cToken::END;
        if(isOnlyType) to.push_back({"", base, false});
        else WHEN(!_parseNames(to, base, isConst, isTypedef)) .ret(false);

        // `;` of the last one can be omitted.
        return _get().type == cToken::END || _expect(";");
    }

    nbool me::_parseNames(cDecls& to, tstr<cType> base, nbool isConst, nbool isTypedef) {
        const cStructType* aStruct = base->cast<cStructType>();
        if(isTypedef && aStruct && aStruct->getTag().empty() && _get().type == cToken::NAME)
            base = tstr<cType>(new cStructType("", aStruct->getFields(), _get().text));

        do {
            cDecl new1{"", base, isTypedef};
            nbool isEachConst = isConst;
            WHEN(!_parseDeclarator(new1, isEachConst)) .ret(false);
            WHEN(new1.name.empty()) .ret(_fail("a name is missing"));
            WHEN(!_skipAttributes()) .ret(false);
            WHEN(_get().is("=")) .ret(_fail("a value can't be here"));
            to.push_back(new1);
        } while(_take(","));

        WHEN(_get().type == cToken::NAME)
            .ret(_fail("`" + (base->isSub<cNamedType>() ? base->toStr() : to.back().name) +
                "` looks like a macro, since a name follows it. remove it"));
        WHEN(_get().is("{")) .ret(_fail("write only the declaration of the function, without its body"));
        return true;
    }

    tstr<cType> me::_parseBase(nbool& isConst) {
        std::multiset<std::string> words;
        tstr<cType> ret;
        while(_err.empty() && _get().type == cToken::NAME) {
            const std::string& it = _get().text;
            if(_take("const") || _take("__const")) isConst = true;
            else if(_isAttribute()) _skipAttributes();
            else if(ret) break; // it's the name of the declaration.
            else if(_isWordOfNumber(it)) {
                words.insert(it);
                _now++;
            } else if(!words.empty()) break;
            else if(_take("struct")) ret = _parseStruct();
            else if(_take("enum")) ret = _parseEnum();
            else if(it == "union") _fail("a union can't be bound. write `void*` instead of a pointer to it");
            else if(_take("void")) ret = new cVoidType();
            else ret = new cNamedType(_takeName());
        }

        WHEN(!_err.empty()) .ret(tstr<cType>());
        if(!words.empty()) {
            std::string name = _normalize(words);
            WHEN(name == "long double") .ret(_failType("long double can't be bound"));
            const cType& found = cNames::getBuiltIns().get(name) OR.ret(_failType("words of the type don't match"));
            ret.bind(found);
        }
        if(!ret) _fail("a type is missing");
        return ret;
    }

    tstr<cType> me::_parseStruct() {
        std::string tag = _get().type == cToken::NAME ? _takeName() : "";
        nbool hasFields = _get().is("{");
        WHEN(!hasFields && tag.empty()) .ret(_failType("a struct needs a name or fields"));
        WHEN(!hasFields) .ret(tstr<cType>(new cStructType(tag)));

        cDecls fields;
        WHEN(!_parseFields(fields)) .ret(tstr<cType>());
        return new cStructType(tag, fields);
    }

    nbool me::_parseFields(cDecls& to) {
        WHEN(!_expect("{")) .ret(false);
        WHEN(++_depth > MAX_DEPTH) .ret(_fail("it's nested too deeply"));
        while(!_take("}")) {
            nbool isConst = false;
            tstr<cType> base = _parseBase(isConst) OR.ret(false);
            WHEN(_get().is(";")) .ret(_fail("a struct without a name inside of a struct can't be bound"));
            do {
                cDecl new1{"", base, false};
                nbool isEachConst = isConst;
                WHEN(!_parseDeclarator(new1, isEachConst)) .ret(false);
                WHEN(_get().is(":")) .ret(_fail("a bit field can't be bound"));
                WHEN(new1.name.empty()) .ret(_fail("a name of the field is missing"));
                const cArrType* arr = new1.type->cast<cArrType>();
                WHEN(arr && arr->len() == 0) .ret(_fail("the length of an array is missing"));
                WHEN(new1.type->isSub<cVoidType>() || new1.type->isSub<cFuncType>())
                    .ret(_fail("a field can't have this type"));
                to.push_back(new1);
            } while(_take(","));
            WHEN(!_expect(";")) .ret(false);
        }
        _depth--;
        WHEN(to.empty()) .ret(_fail("a struct without fields isn't allowed in C"));
        return true;
    }

    tstr<cType> me::_parseEnum() {
        nbool hasTag = _get().type == cToken::NAME;
        if(hasTag) _takeName();
        nbool hasValues = _get().is("{");
        WHEN(!hasTag && !hasValues) .ret(_failType("an enum needs a name or values"));
        WHEN(hasValues && !_skipPair("{", "}")) .ret(tstr<cType>());
        return tstr<cType>(*cNames::getBuiltIns().get("int"));
    }

    nbool me::_isStartOfNested() const {
        // `int (*f)(int)` nests a declarator, but `int (int)` has params. the latter can start with a type only.
        return _get().is("(") && _tokens[_now + 1].is("*");
    }

    nbool me::_parseDeclarator(cDecl& to, nbool& isConst) {
        WHEN(++_depth > MAX_DEPTH) .ret(_fail("it's nested too deeply"));
        while(true)
            if(_take("*")) {
                to.type = tstr<cType>(new cPtrType(*to.type, isConst));
                isConst = false;
            } else if(_take("const")) isConst = true;
            else break;
        WHEN(_get().is("^") || _get().is("&")) .ret(_fail("this isn't C"));

        nbool isOk = _isStartOfNested() ? _parseNested(to) : _parseNamed(to);
        _depth--;
        return isOk;
    }

    nbool me::_parseNamed(cDecl& to) {
        if(_get().type == cToken::NAME) to.name = _takeName();
        return _take("(") ? _parseFuncSuffix(to) : _parseArrSuffixes(to);
    }

    nbool me::_parseNested(cDecl& to) {
        // what follows the parenthesis belongs to the type that the inside points to. so it's read first.
        size_t inside = _now + 1;
        WHEN(!_skipPair("(", ")")) .ret(false);
        WHEN(!(_take("(") ? _parseFuncSuffix(to) : _parseArrSuffixes(to))) .ret(false);
        size_t end = _now;
        _now = inside;
        nbool isConst = false;
        WHEN(!_parseDeclarator(to, isConst) || !_expect(")")) .ret(false);
        _now = end;
        return true;
    }

    nbool me::_parseFuncSuffix(cDecl& to) {
        cDecls ps;
        nbool isVariadic = false;
        WHEN(!_parseParams(ps, isVariadic)) .ret(false);
        WHEN(to.type->isSub<cFuncType>() || to.type->isSub<cArrType>())
            .ret(_fail("a function can't return this type"));
        to.type = tstr<cType>(new cFuncType(*to.type, ps, isVariadic));
        return true;
    }

    nbool me::_parseArrSuffixes(cDecl& to) {
        std::vector<ncnt> lens;
        while(_take("[")) {
            if(lens.empty() && _take("]")) { // only a param can omit it.
                lens.push_back(0);
                continue;
            }
            WHEN(_get().type != cToken::NUM) .ret(_fail("the length of an array has to be a number here"));
            nchar* end = nullptr;
            long len = strtol(_get().text.c_str(), &end, 0);
            WHEN(*end || len <= 0 || len > MAX_ARR_LEN) .ret(_fail("the length of an array is wrong"));
            _now++;
            WHEN(!_expect("]")) .ret(false);
            lens.push_back((ncnt) len);
        }
        // `int x[2][3]` is 2 arrays which have 3 integers.
        for(size_t n = lens.size(); n-- > 0;)
            to.type = tstr<cType>(new cArrType(*to.type, lens[n]));
        return true;
    }

    nbool me::_parseParams(cDecls& to, nbool& isVariadic) {
        if(_get().is("void") && _tokens[_now + 1].is(")")) _now++;
        WHEN(_take(")")) .ret(true);

        do {
            if(_take("...")) {
                isVariadic = true;
                break;
            }
            nbool isConst = false;
            tstr<cType> base = _parseBase(isConst) OR.ret(false);
            cDecl new1{"", base, false};
            WHEN(!_parseDeclarator(new1, isConst)) .ret(false);

            new1.type = new1.type->toParam(isConst);
            new1.isConst = isConst;
            WHEN(new1.type->isSub<cVoidType>()) .ret(_fail("a param can't be void"));
            to.push_back(new1);
        } while(_take(","));
        return _expect(")");
    }

    const cToken& me::_get() const { return _tokens[_now]; }

    nbool me::_take(const nchar* mark) {
        WHEN(!_get().is(mark)) .ret(false);
        _now++;
        return true;
    }

    nbool me::_expect(const nchar* mark) {
        WHEN(_take(mark)) .ret(true);
        return _fail(std::string("`") + mark + "` is expected");
    }

    std::string me::_takeName() { return _tokens[_now++].text; }

    nbool me::_isAttribute() const {
        static const std::set<std::string> inner = {"__attribute__", "__declspec", "__asm__", "__asm"};
        return inner.count(_get().text) > 0;
    }

    nbool me::_skipAttributes() {
        while(_isAttribute()) {
            _now++;
            WHEN(!_skipPair("(", ")")) .ret(false);
        }
        return true;
    }

    nbool me::_skipPair(const nchar* open, const nchar* close) {
        WHEN(!_expect(open)) .ret(false);
        for(nint depth = 1; depth > 0; _now++) {
            WHEN(_get().type == cToken::END) .ret(_fail(std::string("`") + close + "` is expected"));
            if(_get().is(open)) depth++;
            if(_get().is(close)) depth--;
        }
        return true;
    }

    tstr<cType> me::_failType(const std::string& why) {
        _fail(why);
        return tstr<cType>();
    }

    nbool me::_fail(const std::string& why) {
        WHEN(!_err.empty()) .ret(false); // the first one is the cause.
        const cToken& now = _get();
        _err = why + (now.type == cToken::END ? ", but it ended" : ", near `" + now.text + "`") + " at character " +
            std::to_string(now.col) + " of the declaration";
        return false;
    }
} // namespace by
