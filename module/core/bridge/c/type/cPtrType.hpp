/// @file
#pragma once

#include "core/bridge/c/cNames.hpp"

namespace by {

    /** @ingroup core
     *  @brief a pointer of C, including one to a function
     *  @details what it points to is resolved when someone asks. structs can point to each other, so it would never
     *  end otherwise.
     */
    class _nout cPtrType: public cType {
        BY(CLASS(cPtrType, cType))

    public:
        cPtrType(const cType& pointee, nbool isConst);
        cPtrType(const cType& pointee, nbool isConst, const cNames& names);

    public:
        const cType& getPointee() const;
        /** @return whether C promised not to write through this. */
        nbool isConst() const;

        std::string toStr() const override;
        nativeType getNative() const override;
        tstr<cType> resolve(const cNames& names) const override;
        tstr<cType> toHandle() const override;
        void addHelpers(obj& def) const override;
        nbool isSame(const cType& rhs) const override;
        std::string getHint(cFlow flow) const override;

    protected:
        std::string _findUnknown(std::set<std::string>& seen) const override;
        const cMarshalers& _getMarshalers() const override;

    private:
        mutable tstr<cType> _pointee;
        mutable cNames _names;
        mutable nbool _isResolved;
        nbool _isConst;
    };
} // namespace by
