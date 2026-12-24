/// @file
#pragma once

#include "core/common.hpp"
#include <cmath>
#include <limits>

namespace by {

    /** @ingroup core
     *  @brief converts a number without losing its magnitude
     */
    template <typename To, typename From> struct tnumberCast {
        /** @return false if @p val is out of the range of `To`. the fraction of a floating point is dropped. */
        static nbool isFit(From val) {
            if constexpr(std::is_same<To, nbool>::value) return true;
            else if constexpr(std::is_floating_point<To>::value)
                // inf and NaN exist in both.
                return !std::isfinite((double) val) || std::isfinite((To) val);
            else if constexpr(std::is_floating_point<From>::value) {
                // the max value of an integer can be rounded up when it becomes a floating point. 2^n can't.
                From end = std::ldexp((From) 1, std::numeric_limits<To>::digits);
                From begin = std::is_signed<To>::value ? -end : 0;
                return begin <= val && val < end; // NaN is false.
            } else {
                To casted = (To) val;
                return (From) casted == val && (casted < To()) == (val < From());
            }
        }

        static To cast(From val) {
            if constexpr(std::is_same<To, nbool>::value) return val != From();
            else return (To) val;
        }
    };
} // namespace by
