#include "core/bridge/c/marshal/ptrMarshaler.hpp"
#include "core/builtin/ctype/cPtr.hpp"

namespace by {

    BY(DEF_ME(ptrMarshaler))

    nbool me::isMatch(const cType&, const node& mgd, cFlow) const { return mgd.isSub<cPtr>(); }

    std::string me::getFit(const cType&, cFlow) const { return "ctype.ptr"; }

    nbool me::toNative(const cType& type, node& val, void* to, cCall&) const {
        const cPtr& cast = val.cast<cPtr>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        *(void**) to = cast.get();
        return true;
    }

    str me::toMgd(const cType&, const node&, const void* from, cCall&) const { return new cPtr(*(void* const*) from); }
} // namespace by
