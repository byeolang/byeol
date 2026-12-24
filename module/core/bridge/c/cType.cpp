#include "core/bridge/c/cType.hpp"
#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    BY(DEF_ME(cType))

    nativeType me::getNative() const { return nativeType::STRUCT; } // one without fields isn't valid.

    tstr<cType> me::resolve(const cNames& names) const { return *this; }

    tstr<cType> me::toParam(nbool isConst) const { return *this; }

    void me::eachPart(ncnt at, const std::function<void(ncnt at, ncnt len)>& func) const {
        func(at, getNative().getSize());
    }

    tstr<cType> me::toHandle() const { return tstr<cType>(); }

    std::string me::getUnknown() const {
        std::set<std::string> seen;
        return _findUnknown(seen);
    }

    std::string me::_findUnknown(std::set<std::string>& seen) const { return ""; }

    nbool me::isBytes() const { return false; }

    void me::addHelpers(obj& def) const {}

    nbool me::isSame(const cType& rhs) const { return toStr() == rhs.toStr(); }

    const cMarshalers& me::_getMarshalers() const {
        static cMarshalers inner;
        return inner;
    }

    const cMarshaler* me::getMarshaler(const node& mgd, cFlow flow) const {
        for(const cMarshaler* e: _getMarshalers())
            WHEN(e->isMatch(*this, mgd, flow)) .ret(e);
        return nullptr;
    }

    std::string me::getFit(cFlow flow) const {
        for(const cMarshaler* e: _getMarshalers()) {
            std::string fit = e->getFit(*this, flow);
            WHEN(!fit.empty()) .ret(fit);
        }
        return "";
    }

    std::string me::getHint(cFlow flow) const {
        const std::string& fit = getFit(flow);
        return fit.empty() ? ". only 'def' which has ':c' with the same type suits it" :
                             ". `" + fit + "` of byeol suits it";
    }
} // namespace by
