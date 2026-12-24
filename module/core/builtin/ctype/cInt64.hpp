/// @file
#pragma once

#include "core/builtin/ctype/tcInt.hpp"

namespace by {

    /** @ingroup core
     *  @brief 64bit signed integer. every signed integer of C fits in this
     */
    class _nout cInt64: public tcInt<int64_t, cInt64> {
        typedef tcInt<int64_t, cInt64> __superCtype;

        class _nout wType: public ntype {
        public:
            nbool isImmutable() const override;
            const std::string& getName() const override;

        protected:
            const ases& _getAses() const override;
        };
        BY(CLASS(cInt64, __superCtype, wType))

    public:
        cInt64() = default;
        cInt64(int64_t val);
    };
} // namespace by
