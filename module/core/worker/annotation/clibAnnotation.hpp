/// @file
#pragma once

#include "core/worker/annotation/annotation.hpp"

namespace by {

    /** @ingroup core
     *  @brief `:clib("name")` binds a library of C to `def`
     *  @details several names can be given, because one library often has different names on each platform.
     */
    class _nout clibAnnotation: public annotation {
        BY(CLASS(clibAnnotation, annotation))

    public:
        const std::string& getName() const override;
        node* annotate(node& def, errReport& rpt) const override;
    };
} // namespace by
