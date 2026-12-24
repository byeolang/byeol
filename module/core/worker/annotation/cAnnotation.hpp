/// @file
#pragma once

#include "core/bridge/c/cType.hpp"
#include "core/worker/annotation/annotation.hpp"

namespace by {

    class func;

    /** @ingroup core
     *  @brief `:c("int abs(int n)")` binds a declaration of C to a definition of byeol
     *  @details what it does depends on the declaration:
     *    - a function: the abstract function beneath calls it.
     *    - a typedef or a struct: the type beneath stands for it.
     */
    class _nout cAnnotation: public annotation {
        BY(CLASS(cAnnotation, annotation))

    public:
        const std::string& getName() const override;
        node* annotate(node& def, errReport& rpt) const override;

    private:
        cDecls _parse(errReport& rpt) const;
        node* _annotateFunc(func& def, const cDecls& decls, errReport& rpt) const;
    };
} // namespace by
