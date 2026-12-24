/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    /** @ingroup core
     *  @brief a struct of C. it's incomplete if only its name is known, like `FILE`
     */
    class _nout cStructType: public cType {
        BY(CLASS(cStructType, cType))

    public:
        /** @brief an incomplete one. */
        cStructType(const std::string& tag);
        /** @param alias the name of its typedef, which identifies it if there is no tag. */
        cStructType(const std::string& tag, const cDecls& fields, const std::string& alias = "");

    public:
        /** @return `x` of `struct x`, which can be empty. */
        const std::string& getTag() const;
        nbool isComplete() const;
        const cDecls& getFields() const;

        std::string toStr() const override;
        nativeType getNative() const override;
        void eachPart(ncnt at, const std::function<void(ncnt at, ncnt len)>& func) const override;
        tstr<cType> resolve(const cNames& names) const override;
        tstr<cType> toHandle() const override;
        void addHelpers(obj& def) const override;

    protected:
        std::string _findUnknown(std::set<std::string>& seen) const override;
        const cMarshalers& _getMarshalers() const override;

    private:
        std::string _tag;
        std::string _alias;
        cDecls _fields;
        nbool _isComplete;
        nativeType _native;
    };
} // namespace by
