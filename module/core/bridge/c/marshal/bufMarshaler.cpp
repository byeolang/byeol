#include "core/bridge/c/marshal/bufMarshaler.hpp"
#include "core/bridge/c/type/cCharType.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/builtin/ctype/cBuf.hpp"

namespace by {

    BY(DEF_ME(bufMarshaler))

    nbool me::isMatch(const cType& type, const node& mgd, cFlow flow) const {
        return flow == TO_C && mgd.isSub<cBuf>() && ((const cPtrType&) type).getPointee().isBytes();
    }

    std::string me::getFit(const cType& type, cFlow flow) const {
        const cPtrType& ptr = (const cPtrType&) type;
        return flow == TO_C && !ptr.isConst() && ptr.getPointee().isSub<cCharType>() ? "ctype.buf" : "";
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall&) const {
        const cBuf& cast = val.cast<cBuf>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        *(void**) to = cast.get();
        return true;
    }
} // namespace by
