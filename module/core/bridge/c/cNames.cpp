#include "core/bridge/c/cNames.hpp"
#include "core/bridge/c/type/cCharType.hpp"
#include "core/bridge/c/type/cStructType.hpp"
#include "core/bridge/c/type/cVoidType.hpp"
#include "core/bridge/c/type/tcScalarType.hpp"
#include <cstddef>
#include <ctime>

namespace by {

    BY(DEF_ME(cNames))

    const me& me::getBuiltIns() {
        static me inner = []() {
            me ret;
            ret.add("void", *new cVoidType());
            ret.add("char", *new cCharType());
#define _X(...) ret.add(#__VA_ARGS__, *new tcScalarType<__VA_ARGS__>(#__VA_ARGS__));
            _X(bool)
            _X(signed char)
            _X(unsigned char)
            _X(short)
            _X(unsigned short)
            _X(int)
            _X(unsigned int)
            _X(long)
            _X(unsigned long)
            _X(long long)
            _X(unsigned long long)
            _X(float)
            _X(double)
            _X(wchar_t)
            _X(int8_t)
            _X(uint8_t)
            _X(int16_t)
            _X(uint16_t)
            _X(int32_t)
            _X(uint32_t)
            _X(int64_t)
            _X(uint64_t)
            _X(intptr_t)
            _X(uintptr_t)
            _X(size_t)
            _X(ptrdiff_t)
            _X(time_t)
            _X(clock_t)
#undef _X
            ret.add("_Bool", *ret.get("bool"));
            ret.add("ssize_t", *new tcScalarType<ptrdiff_t>("ssize_t"));
            return ret;
        }();
        return inner;
    }

    const cType* me::get(const std::string& name) const {
        auto e = _types->find(name);
        return e == _types->end() || _hiddens.count(name) ? nullptr : e->second.get();
    }

    me me::without(const std::string& name) const {
        me ret(*this);
        ret._hiddens.insert(name);
        return ret;
    }

    me me::ofFields(const std::string& name) const {
        me ret = without(name);
        ret._isInStruct = true;
        return ret;
    }

    me me::ofPointee() const {
        me ret(*this);
        if(_isInStruct) ret._hiddens.clear();
        ret._isInStruct = false;
        return ret;
    }

    void me::add(const std::string& name, const cType& type) {
        auto new1 = std::make_shared<types>(*_types);
        (*new1)[name].bind(type);
        _types = new1;
    }

    void me::add(const cDecls& decls) {
        for(const cDecl& e: decls) {
            if(e.isTypedef) add(e.name, *e.type);
            const cStructType& cast = e.type->cast<cStructType>() OR_CONTINUE;
            if(cast.isComplete() && !cast.getTag().empty()) add("struct " + cast.getTag(), cast);
        }
    }

    void me::add(const me& rhs) {
        auto new1 = std::make_shared<types>(*_types);
        for(const auto& e: *rhs._types)
            (*new1)[e.first] = e.second;
        _types = new1;
    }
} // namespace by
