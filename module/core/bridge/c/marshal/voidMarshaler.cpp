#include "core/bridge/c/marshal/voidMarshaler.hpp"
#include "core/builtin/scalar/nVoid.hpp"

namespace by {

    BY(DEF_ME(voidMarshaler))

    nbool me::isMatch(const cType&, const node& mgd, cFlow flow) const {
        return flow != BOTH_WAYS && mgd.isSub<nVoid>();
    }

    std::string me::getFit(const cType&, cFlow flow) const { return flow == FROM_C ? "void" : ""; }

    nbool me::toNative(const cType&, node&, void*, cCall&) const { return true; }

    str me::toMgd(const cType&, const node&, const void*, cCall&) const { return nVoid::singleton(); }
} // namespace by
