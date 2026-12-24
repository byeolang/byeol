#include "core/builtin/ctype/cInt64.hpp"
#include "core/builtin/scalar.hpp"
#include "core/builtin/ctype/cFloat64.hpp"
#include "core/builtin/ctype/cUint64.hpp"

namespace by {

    BY(DEF_ME(cInt64))

    nbool me::wType::isImmutable() const { return true; }

    const std::string& me::wType::getName() const {
        static std::string inner("ctype.int64");
        return inner;
    }

    const ases& me::wType::_getAses() const {
        static ases inner(*new tnumberAs<nInt, cInt64>(), *new tnumberAs<nByte, cInt64>(),
            *new tnumberAs<nFlt, cInt64>(), *new tnumberAs<nBool, cInt64>(), *new tnumberAs<cUint64, cInt64>(),
            *new tnumberAs<cFloat64, cInt64>(), *new tcNumberAsStr<cInt64>());
        return inner;
    }

    me::cInt64(int64_t val): super(val) {}
} // namespace by
