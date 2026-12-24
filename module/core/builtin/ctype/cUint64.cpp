#include "core/builtin/ctype/cUint64.hpp"
#include "core/builtin/scalar.hpp"
#include "core/builtin/ctype/cFloat64.hpp"
#include "core/builtin/ctype/cInt64.hpp"

namespace by {

    BY(DEF_ME(cUint64))

    nbool me::wType::isImmutable() const { return true; }

    const std::string& me::wType::getName() const {
        static std::string inner("ctype.uint64");
        return inner;
    }

    const ases& me::wType::_getAses() const {
        static ases inner(*new tnumberAs<nInt, cUint64>(), *new tnumberAs<nByte, cUint64>(),
            *new tnumberAs<nFlt, cUint64>(), *new tnumberAs<nBool, cUint64>(), *new tnumberAs<cInt64, cUint64>(),
            *new tnumberAs<cFloat64, cUint64>(), *new tcNumberAsStr<cUint64>());
        return inner;
    }

    me::cUint64(uint64_t val): super(val) {}
} // namespace by
