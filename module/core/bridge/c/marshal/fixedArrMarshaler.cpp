#include "core/bridge/c/marshal/fixedArrMarshaler.hpp"
#include "core/bridge/c/marshal/elems.hpp"
#include "core/bridge/c/type/cArrType.hpp"
#include "core/builtin/container/mgd/arr.hpp"

namespace by {

    BY(DEF_ME(fixedArrMarshaler))

    nbool me::isMatch(const cType& type, const node& mgd, cFlow) const {
        str elem = elems::getType(mgd) OR.ret(false);
        return ((const cArrType&) type).getElem().getMarshaler(*elem, BOTH_WAYS) != nullptr;
    }

    std::string me::getFit(const cType& type, cFlow) const {
        std::string elem = ((const cArrType&) type).getElem().getFit(BOTH_WAYS);
        return elem.empty() ? "" : elem + "[]";
    }

    nbool me::verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const {
        return elems::verify(((const cArrType&) type).getElem(), BOTH_WAYS, mgd, names, rpt);
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall& call) const {
        const cArrType& c = (const cArrType&) type;
        arr& cast = val.cast<arr>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        WHEN(cast.len() > c.len()) .exErr(C_TOO_LONG, cast.len(), type.toStr(), c.len()).ret(false);
        return elems::toNative(c.getElem(), BOTH_WAYS, cast, to, call);
    }

    str me::toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const {
        const cArrType& c = (const cArrType&) type;
        str elem = elems::getType(mgd) OR.ret(str());
        const cMarshaler& marshaler = c.getElem().getMarshaler(*elem, BOTH_WAYS) OR.ret(str());
        ncnt size = c.getElem().getNative().getSize();
        tstr<arr> ret = new arr(*elem);
        for(nidx n = 0; n < c.len(); n++) {
            str val = marshaler.toMgd(c.getElem(), *elem, (const nuchar*) from + n * size, call) OR.ret(str());
            ret->add(*val);
        }
        return *ret;
    }
} // namespace by
