/// @file
#pragma once

#include "core/builtin/scalar/nStr.hpp"
#include "core/type/as/tas.hpp"
#include "core/type/as/tnumberCast.hpp"

namespace by {

    /** @ingroup core
     *  @brief conversion between two scalar nodes which hold a number
     *  @details a value out of the range is an error, never a truncated one.
     */
    template <typename To, typename From> class tnumberAs: public tas<To, From> {
        typedef tas<To, From> __superNumberAs;
        BY(CLASS(tnumberAs, __superNumberAs))
        typedef tnumberCast<typename To::trait, typename From::trait> caster;

    protected:
        str _onAs(const From& me, const type& to) const override {
            WHEN(!caster::isFit(me.get())) .exErr(NUM_OUT_OF_RANGE, me.template as<nStr>()->get(), to).ret(str());
            return new To(caster::cast(me.get()));
        }
    };
} // namespace by
