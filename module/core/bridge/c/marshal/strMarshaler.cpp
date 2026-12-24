#include "core/bridge/c/marshal/strMarshaler.hpp"
#include "core/bridge/c/type/cCharType.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/bridge/c/type/cVoidType.hpp"
#include "core/bridge/c/type/tcScalarType.hpp"

namespace by {

    BY(DEF_ME(strMarshaler))

    nbool me::isMatch(const cType& type, const node& mgd, cFlow flow) const {
        WHEN(!mgd.isSub<nStr>()) .ret(false);
        const cPtrType& ptr = (const cPtrType&) type;
        const cType& to = ptr.getPointee();
        // some libraries write a string as these, but it can be just bytes. so it's not recommended.
        nbool isBytes = ptr.isConst() &&
            ((flow != BOTH_WAYS && to.isSub<tcScalarType<nuchar>>()) || (flow == TO_C && to.isSub<cVoidType>()));
        return isBytes || !getFit(type, flow).empty();
    }

    std::string me::getFit(const cType& type, cFlow flow) const {
        const cPtrType& ptr = (const cPtrType&) type;
        // C can write to it through a pointer without `const`, but `str` of byeol is immutable.
        WHEN(flow == BOTH_WAYS || (flow == TO_C && !ptr.isConst())) .ret("");
        return _isChar(ptr.getPointee()) ? "str" : "";
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall& call) const {
        const nStr& cast = val.cast<nStr>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        WHEN(cast.get().find('\0') != std::string::npos) .exErr(C_STR_HAS_NUL).ret(false);

        *(const void**) to = _toAddr(cast.get(), call);
        return true;
    }

    str me::toMgd(const cType& type, const node&, const void* from, cCall&) const {
        const void* addr = *(const void* const*) from;
        WHEN(!addr) .exErr(C_NUL_STR).ret(str());
        return new nStr(_toStr(addr));
    }

    nbool me::_isChar(const cType& elem) const { return elem.isSub<cCharType>(); }

    const void* me::_toAddr(const std::string& val, cCall&) const { return val.c_str(); }

    std::string me::_toStr(const void* addr) const { return (const nchar*) addr; }
} // namespace by
