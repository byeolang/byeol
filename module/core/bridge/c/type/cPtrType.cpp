#include "core/bridge/c/type/cPtrType.hpp"
#include "core/bridge/c/bind/cHelper.hpp"
#include "core/bridge/c/marshal/bufMarshaler.hpp"
#include "core/bridge/c/marshal/arrMarshaler.hpp"
#include "core/bridge/c/marshal/callbackMarshaler.hpp"
#include "core/bridge/c/marshal/handleMarshaler.hpp"
#include "core/bridge/c/marshal/ptrMarshaler.hpp"
#include "core/bridge/c/marshal/structPtrMarshaler.hpp"
#include "core/bridge/c/marshal/wideStrMarshaler.hpp"
#include "core/bridge/c/type/cFuncType.hpp"
#include "core/bridge/c/type/cStructType.hpp"

namespace by {

    BY(DEF_ME(cPtrType))

    me::cPtrType(const cType& pointee, nbool isConst): _pointee(pointee), _isResolved(true), _isConst(isConst) {}

    me::cPtrType(const cType& pointee, nbool isConst, const cNames& names):
        _pointee(pointee), _names(names), _isResolved(false), _isConst(isConst) {}

    const cType& me::getPointee() const {
        if(!_isResolved) {
            _isResolved = true;
            _pointee = _pointee->resolve(_names);
            _names = cNames();
        }
        return *_pointee;
    }

    nbool me::isConst() const { return _isConst; }

    std::string me::toStr() const {
        const cType& to = getPointee();
        const cFuncType* func = to.cast<cFuncType>();
        WHEN(func) .ret(func->toStr("(*)"));
        const std::string& star = to.isSub<cPtrType>() ? "*" : " *";
        // `const` of a pointer comes after it, like `char *const *`.
        WHEN(_isConst && to.isSub<cPtrType>()) .ret(to.toStr() + "const *");
        return (_isConst ? "const " : "") + to.toStr() + star;
    }

    nativeType me::getNative() const { return nativeType::PTR; }

    tstr<cType> me::resolve(const cNames& names) const { return new me(*_pointee, _isConst, names.ofPointee()); }

    std::string me::_findUnknown(std::set<std::string>& seen) const { return getPointee()._findUnknown(seen); }

    tstr<cType> me::toHandle() const { return *this; }

    void me::addHelpers(obj& def) const { cHelper::addForHandle(def); }

    nbool me::isSame(const cType& rhs) const {
        const me& cast = rhs.cast<me>() OR.ret(false);
        return getPointee().isSame(cast.getPointee());
    }

    std::string me::getHint(cFlow flow) const {
        const cType& to = getPointee();
        nbool isFunc = to.isSub<cFuncType>() && flow != FROM_C;
        WHEN(isFunc) .ret(". a function which has the same signature suits it");
        WHEN(to.isSub<cStructType>()) .ret(". 'def' which has ':c' with `" + to.toStr() + "` suits it");
        return super::getHint(flow);
    }

    const cMarshalers& me::_getMarshalers() const {
        static strMarshaler aStr;
        static wideStrMarshaler aWideStr;
        static bufMarshaler aBuf;
        static handleMarshaler aHandle;
        static structPtrMarshaler aStruct;
        static callbackMarshaler aCallback;
        static arrMarshaler aArr;
        static ptrMarshaler aPtr;
        static cMarshalers inner = {&aStr, &aWideStr, &aBuf, &aHandle, &aStruct, &aCallback, &aArr, &aPtr};
        return inner;
    }
} // namespace by
