/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    /** @ingroup core
     *  @brief `char` of C
     *  @details C doesn't define whether it has a sign. so it's regarded as a character, not as a number.
     */
    class _nout cCharType: public cType {
        BY(CLASS(cCharType, cType))

    public:
        std::string toStr() const override;
        nativeType getNative() const override;
        nbool isBytes() const override;

    protected:
        const cMarshalers& _getMarshalers() const override;
    };
} // namespace by
