/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    /** @ingroup core
     *  @brief `void` of C
     */
    class _nout cVoidType: public cType {
        BY(CLASS(cVoidType, cType))

    public:
        std::string toStr() const override;
        nativeType getNative() const override;
        nbool isBytes() const override;
        tstr<cType> toHandle() const override;
        void addHelpers(obj& def) const override;

    protected:
        const cMarshalers& _getMarshalers() const override;
    };
} // namespace by
