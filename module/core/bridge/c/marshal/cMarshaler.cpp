#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    BY(DEF_ME(cMarshaler))

    std::string me::getFit(const cType& type, cFlow flow) const { return ""; }

    nbool me::verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const { return true; }

    str me::toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const { return str(); }

    str me::update(const cType& type, node& old, const void* from, cCall& call) const {
        return toMgd(type, old, from, call);
    }
} // namespace by
