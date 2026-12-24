/// @file
#pragma once

#include "core/ast/baseFunc.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/bind/cSignature.hpp"
#include "core/type/funcType.hpp"

namespace by {

    class func;

    /** @ingroup core
     *  @brief a function of C, which looks like an ordinary one of byeol
     *  @details its signature is written twice: once in byeol and once in C by `:c`. both are compared when it's
     *  linked. the verifier links it, so mistakes are found before `main()` runs.
     */
    class _nout cFunc: public baseFunc {
        BY(ME(cFunc, baseFunc), CLONE(cFunc), VISIT())
        friend class coreInternal;

    public:
        cFunc(const func& mgd, const std::string& name, const cFuncType& type);

    public:
        const ntype& getType() const override;

        const baseObj& getOrigin() const override;

        /**
         * @brief compares both signatures and finds the function in the library
         * @return false if they don't match. it adds every reason to @p rpt.
         */
        nbool link(errReport& rpt);

        using super::eval;
        str eval(const args& a) override;

        void onCloneDeep(const clonable& from) override;

    private:
        /** @return names that types of the signature can use. */
        cNames _makeNames() const;
        void* _findAddr(errReport& rpt) const;
        str _call(args& a) const;

    private:
        tstr<obj> _org;
        funcType _type;
        std::string _name;
        tstr<cFuncType> _cType;

        // these are known after it's linked:
        cSignature _sign;
        void* _addr;
    };
} // namespace by
