/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    /** @ingroup core
     *  @brief a fixed array inside of a struct, like `char name[32]`
     *  @details an array of a parameter isn't this, since C regards it as a pointer.
     */
    class _nout cArrType: public cType {
        BY(CLASS(cArrType, cType))

    public:
        cArrType(const cType& elem, ncnt len);

    public:
        const cType& getElem() const;
        ncnt len() const;

        std::string toStr() const override;
        nativeType getNative() const override;
        void eachPart(ncnt at, const std::function<void(ncnt at, ncnt len)>& func) const override;
        tstr<cType> resolve(const cNames& names) const override;
        tstr<cType> toParam(nbool isConst) const override;
        nbool isSame(const cType& rhs) const override;

    protected:
        std::string _findUnknown(std::set<std::string>& seen) const override;
        const cMarshalers& _getMarshalers() const override;

    private:
        tstr<cType> _elem;
        ncnt _len;
    };
} // namespace by
