/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    /** @ingroup core
     *  @brief a name whose meaning isn't known yet
     *  @details what remains after @ref resolve() is either bound to a definition of byeol, or a mistake.
     */
    class _nout cNamedType: public cType {
        BY(CLASS(cNamedType, cType))

    public:
        cNamedType(const std::string& name);

    public:
        std::string toStr() const override;
        tstr<cType> resolve(const cNames& names) const override;
        void addHelpers(obj& def) const override;

    protected:
        std::string _findUnknown(std::set<std::string>& seen) const override;

    private:
        std::string _name;
    };
} // namespace by
