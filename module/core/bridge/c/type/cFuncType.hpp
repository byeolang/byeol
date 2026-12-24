/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    /** @ingroup core
     *  @brief a signature of a function of C
     */
    class _nout cFuncType: public cType {
        BY(CLASS(cFuncType, cType))

    public:
        cFuncType(const cType& ret, const cDecls& params, nbool isVariadic);

    public:
        const cType& getRet() const;
        const cDecls& getParams() const;
        nbool isVariadic() const;

        std::string toStr() const override;
        /** @param middle what comes between the return type and params. */
        std::string toStr(const std::string& middle) const;
        tstr<cType> resolve(const cNames& names) const override;
        tstr<cType> toParam(nbool isConst) const override;
        nbool isSame(const cType& rhs) const override;

    protected:
        std::string _findUnknown(std::set<std::string>& seen) const override;

    private:
        tstr<cType> _ret;
        cDecls _params;
        nbool _isVariadic;
    };
} // namespace by
