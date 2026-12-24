#include "core/builtin/ctype/cFloat64.hpp"
#include "core/builtin/scalar.hpp"
#include "core/builtin/ctype/cInt64.hpp"
#include "core/builtin/ctype/cUint64.hpp"

#include <cmath>
#include <cstring>

namespace by {

    BY(DEF_ME(cFloat64))

    nbool me::wType::isImmutable() const { return true; }

    const std::string& me::wType::getName() const {
        static std::string inner("ctype.float64");
        return inner;
    }

    const ases& me::wType::_getAses() const {
        static ases inner(*new tnumberAs<nInt, cFloat64>(), *new tnumberAs<nByte, cFloat64>(),
            *new tnumberAs<nFlt, cFloat64>(), *new tnumberAs<nBool, cFloat64>(), *new tnumberAs<cInt64, cFloat64>(),
            *new tnumberAs<cUint64, cFloat64>(), *new tcNumberAsStr<cFloat64>());
        return inner;
    }

    me::cFloat64(double val): super(val) {}

    std::string me::asStr() const {
        nchar buf[64];
        for(nint precision = 1; precision <= std::numeric_limits<double>::max_digits10; precision++) {
            snprintf(buf, sizeof(buf), "%.*g", precision, get());
            if(strtod(buf, nullptr) == get()) break;
        }

        // `%g` turns 10 into 1e+01 if the precision is 1.
        double size = std::fabs(get());
        nbool isPlain = 1 <= size && size < 1e15;
        nint digits = isPlain ? (nint) std::log10(size) + 1 : 0;
        if(isPlain && strchr(buf, 'e')) snprintf(buf, sizeof(buf), "%.*g", digits, get());
        return buf;
    }

    tstr<scalar> me::_div(const scalar& rhs, nbool reversed) const {
        return _calc(rhs, reversed, [](double l, double r) { return l / r; });
    }

    tstr<scalar> me::_mod(const scalar& rhs, nbool reversed) const {
        return _calc(rhs, reversed, [](double l, double r) { return std::fmod(l, r); });
    }
} // namespace by
