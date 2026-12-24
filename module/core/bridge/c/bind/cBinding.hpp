/// @file
#pragma once

#include "core/ast/baseObj.hpp"
#include "core/bridge/c/cNames.hpp"

namespace by {

    /** @ingroup core
     *  @brief declarations of C which were attached to a definition of byeol by `:c`
     *  @details it's kept as a hidden sub of the definition.
     */
    class _nout cBinding: public baseObj {
        class _nout wType: public ntype {
        public:
            const std::string& getName() const override;
        };
        BY(CLASS(cBinding, baseObj, wType))

    public:
        enum verification {
            NOT_VERIFIED,
            OK,
            WRONG
        };

    public:
        /** @return nullptr if nothing is attached to @p def. */
        static me* get(const node& def);
        /** @brief attaches @p decls to @p def. they are added if there are some already. */
        static void attach(node& def, const cDecls& decls);

    public:
        /**
         * @brief settles what bindings of @p mgds mean, including the ones of their params and fields
         * @details names can be declared at any of them. so the answer isn't known by looking at each one.
         * @return every name they declared, and built-ins.
         */
        static cNames resolveAll(const std::vector<const node*>& mgds);

        /** @brief checks @p def itself, even if no function uses it.
         *  @return false if it has a mistake. reasons are added to @p rpt. */
        static nbool verify(const node& def, errReport& rpt);

        /** @return the type of C that the definition stands for. it's a struct if there is one.
         *          nullptr if nothing is declared. */
        const cType* getRepresent() const;

        /** @return whether fields were compared with the ones of C. */
        verification getVerification() const;
        void setVerification(verification new1);

        const baseObj& getOrigin() const override;

    private:
        /** @brief finds bindings that @p mgd refers to. */
        static void _collect(const node& mgd, std::vector<me*>& to, std::vector<str>& seen);
        void _resolve(const cNames& names);
        const cType* _findRepresent() const;

    private:
        std::string _name; // of the definition.
        cDecls _decls;
        cNames _names;
        tstr<cType> _rep;
        verification _verification = NOT_VERIFIED;
    };
} // namespace by
