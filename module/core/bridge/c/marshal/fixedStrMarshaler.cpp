#include "core/bridge/c/marshal/fixedStrMarshaler.hpp"
#include "core/bridge/c/type/cArrType.hpp"
#include "core/bridge/c/type/cCharType.hpp"
#include "core/builtin/scalar/nStr.hpp"
#include <algorithm>
#include <cstring>

namespace by {

    BY(DEF_ME(fixedStrMarshaler))

    nbool me::isMatch(const cType& type, const node& mgd, cFlow flow) const {
        return mgd.isSub<nStr>() && !getFit(type, flow).empty();
    }

    std::string me::getFit(const cType& type, cFlow) const {
        return ((const cArrType&) type).getElem().isSub<cCharType>() ? "str" : "";
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall&) const {
        const nStr& cast = val.cast<nStr>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        const std::string& it = cast.get();
        WHEN(it.find('\0') != std::string::npos) .exErr(C_STR_HAS_NUL).ret(false);
        // it can be full without 0 at the end. C allows it, and so what C wrote can be written back.
        ncnt max = ((const cArrType&) type).len();
        WHEN((ncnt) it.size() > max) .exErr(C_TOO_LONG, it.size(), type.toStr(), max).ret(false);

        memcpy(to, it.c_str(), it.size());
        return true;
    }

    str me::toMgd(const cType& type, const node&, const void* from, cCall&) const {
        const nchar* begin = (const nchar*) from;
        const nchar* end = begin + ((const cArrType&) type).len();
        return new nStr(std::string(begin, std::find(begin, end, '\0')));
    }
} // namespace by
