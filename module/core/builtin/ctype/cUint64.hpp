/// @file
#pragma once

#include "core/builtin/ctype/tcInt.hpp"

namespace by {

    /** @ingroup core
     *  @brief 64bit unsigned integer. `size_t` and other unsigned integers of C fit in this
     */
    class _nout cUint64: public tcInt<uint64_t, cUint64> {
        typedef tcInt<uint64_t, cUint64> __superCtype;

        class _nout wType: public ntype {
        public:
            nbool isImmutable() const override;
            const std::string& getName() const override;

        protected:
            const ases& _getAses() const override;
        };
        BY(CLASS(cUint64, __superCtype, wType))

    public:
        cUint64() = default;
        cUint64(uint64_t val);
    };
} // namespace by
