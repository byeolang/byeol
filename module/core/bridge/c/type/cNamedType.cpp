#include "core/bridge/c/type/cNamedType.hpp"
#include "core/bridge/c/bind/cHelper.hpp"
#include "core/bridge/c/cNames.hpp"

namespace by {

    BY(DEF_ME(cNamedType))

    me::cNamedType(const std::string& name): _name(name) {}

    std::string me::toStr() const { return _name; }

    tstr<cType> me::resolve(const cNames& names) const {
        const cType& found = names.get(_name) OR.ret(tstr<cType>(*this));
        return found.resolve(names.without(_name));
    }

    std::string me::_findUnknown(std::set<std::string>&) const { return _name; }

    void me::addHelpers(obj& def) const { cHelper::addForHandle(def); }
} // namespace by
