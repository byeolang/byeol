/// @file
#pragma once

#include "core/builtin/scalar/nStr.hpp"
#include "core/type/as/tas.hpp"

namespace by {

    /** @ingroup core
     *  @brief conversion from a @ref tcNumber to `str`
     */
    template <typename From> class tcNumberAsStr: public tas<nStr, From> {
        typedef tas<nStr, From> __superAsStr;
        BY(CLASS(tcNumberAsStr, __superAsStr))

    protected:
        str _onAs(const From& me, const type& to) const override { return new nStr(me.asStr()); }
    };
} // namespace by
