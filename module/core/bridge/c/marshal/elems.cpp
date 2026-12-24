#include "core/bridge/c/marshal/elems.hpp"
#include "core/bridge/c/marshal/cMarshaler.hpp"
#include "core/builtin/container/mgd/arr.hpp"

namespace by {

    BY(DEF_ME(elems))

    str me::getType(const node& mgd) {
        WHEN(!mgd.isSub<arr>()) .ret(str());
        const params& ps = mgd.getType().getParams();
        WHEN(ps.len() != 1) .ret(str());
        return ps[0].getOrigin().as<node>();
    }

    nbool me::verify(const cType& elem, cFlow flow, const node& mgd, const cNames& names, errReport& rpt) {
        str type = getType(mgd) OR.ret(false);
        const cMarshaler& marshaler = elem.getMarshaler(*type, flow) OR.ret(false);
        return marshaler.verify(elem, *type, names, rpt);
    }

    nbool me::toNative(const cType& elem, cFlow flow, arr& from, void* to, cCall& call) {
        str mgd = getType(from) OR.ret(false);
        const cMarshaler& marshaler = elem.getMarshaler(*mgd, flow) OR.ret(false);
        ncnt size = elem.getNative().getSize();
        for(nidx n = 0; n < from.len(); n++)
            WHEN(!marshaler.toNative(elem, from[n], (nuchar*) to + n * size, call)) .ret(false);
        return true;
    }

    nbool me::update(const cType& elem, cFlow flow, const void* from, ncnt len, arr& to, cCall& call) {
        str mgd = getType(to) OR.ret(false);
        const cMarshaler& marshaler = elem.getMarshaler(*mgd, flow) OR.ret(false);
        ncnt size = elem.getNative().getSize();
        for(nidx n = 0; n < len && n < to.len(); n++) { // a callback can change the length.
            str val = marshaler.update(elem, to[n], (const nuchar*) from + n * size, call) OR.ret(false);
            to.set(n, *val);
        }
        return true;
    }
} // namespace by
