/// @file
#pragma once

#include "core/builtin/ctype/tcNumber.hpp"

namespace by {

    /** @ingroup core
     *  @brief 64bit floating point, `double` of C. `flt` is 32bit
     */
    class _nout cFloat64: public tcNumber<double, cFloat64> {
        typedef tcNumber<double, cFloat64> __superCtype;

        class _nout wType: public ntype {
        public:
            nbool isImmutable() const override;
            const std::string& getName() const override;

        protected:
            const ases& _getAses() const override;
        };
        BY(CLASS(cFloat64, __superCtype, wType))

    public:
        cFloat64() = default;
        cFloat64(double val);

    public:
        /** @return the shortest one which can be restored to the same value. */
        std::string asStr() const;

    protected:
        tstr<scalar> _div(const scalar& rhs, nbool reversed) const override;
        tstr<scalar> _mod(const scalar& rhs, nbool reversed) const override;
    };
} // namespace by
