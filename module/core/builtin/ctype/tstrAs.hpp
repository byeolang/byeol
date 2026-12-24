/// @file
#pragma once

#include "core/builtin/scalar/nStr.hpp"
#include "core/type/as/tas.hpp"
#include <cerrno>
#include <cstdlib>

namespace by {

    /** @ingroup core
     *  @brief conversion from `str` to a number
     *  @details the whole string should be a number. a prefix `0x` or `0` works for integers.
     */
    template <typename To> class tstrAs: public tas<To, nStr> {
        typedef tas<To, nStr> __superStrAs;
        BY(CLASS(tstrAs, __superStrAs))
        typedef typename To::trait T;

    protected:
        str _onAs(const nStr& me, const type& to) const override {
            const nchar* begin = me.get().c_str();
            nchar* end = nullptr;
            errno = 0;
            T val = _parse(begin, &end);
            WHEN(end == begin || *end != '\0' || _isOver(val)) .exErr(NOT_A_NUM, me.get(), to).ret(str());
            return new To(val);
        }

    private:
        /** @brief too small floats are fine: they are just close to 0. */
        static nbool _isOver(T val) {
            WHEN(errno != ERANGE) .ret(false);
            if constexpr(std::is_floating_point<T>::value) return val > 1 || val < -1;
            else return true;
        }

        static T _parse(const nchar* it, nchar** end) {
            if constexpr(std::is_floating_point<T>::value) return (T) strtod(it, end);
            else if constexpr(std::is_signed<T>::value) return (T) strtoll(it, end, 0);
            else {
                // strtoull() accepts '-1' as the max value.
                *end = (nchar*) it;
                WHEN(std::string(it).find('-') != std::string::npos) .ret(T());
                return (T) strtoull(it, end, 0);
            }
        }
    };
} // namespace by
