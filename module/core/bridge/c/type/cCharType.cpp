#include "core/bridge/c/type/cCharType.hpp"
#include "core/bridge/c/marshal/tnumberMarshaler.hpp"

namespace by {

    BY(DEF_ME(cCharType))

    std::string me::toStr() const { return "char"; }

    nativeType me::getNative() const { return nativeType::makeInt(1, std::is_signed<char>::value); }

    nbool me::isBytes() const { return true; }

    const cMarshalers& me::_getMarshalers() const {
        static tnumberMarshaler<nuchar, nByte> aByte;
        static cMarshalers inner = {&aByte};
        return inner;
    }
} // namespace by
