#include "core/bridge/c/type/cVoidType.hpp"
#include "core/bridge/c/bind/cHelper.hpp"
#include "core/bridge/c/marshal/voidMarshaler.hpp"
#include "core/bridge/c/type/cPtrType.hpp"

namespace by {

    BY(DEF_ME(cVoidType))

    std::string me::toStr() const { return "void"; }

    nativeType me::getNative() const { return nativeType::NONE; }

    nbool me::isBytes() const { return true; }

    tstr<cType> me::toHandle() const { return new cPtrType(*this, false); }

    void me::addHelpers(obj& def) const { cHelper::addForHandle(def); } // like `typedef void CURL`.

    const cMarshalers& me::_getMarshalers() const {
        static voidMarshaler aVoid;
        static cMarshalers inner = {&aVoid};
        return inner;
    }
} // namespace by
