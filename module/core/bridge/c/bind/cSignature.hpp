/// @file
#pragma once

#include "core/bridge/c/cNames.hpp"
#include "core/bridge/c/type/cFuncType.hpp"

namespace by {

    class args;
    class baseFunc;
    class cCall;
    class cMarshaler;

    /** @ingroup core
     *  @brief how each param and the return value are converted between a function of byeol and one of C
     */
    class _nout cSignature {
        BY(ME(cSignature))

    public:
        struct conversion {
            tstr<cType> type;
            const cMarshaler* marshaler;
            str mgd; // the type of byeol.
        };

    public:
        cSignature();

    public:
        /**
         * @brief compares both signatures
         * @param type has to be resolved.
         * @param name to show in errors.
         * @param flow which way arguments go: TO_C if byeol calls C, FROM_C if C calls byeol back.
         * @return false if they don't match. it adds every reason to @p rpt.
         */
        nbool link(const cFuncType& type, const baseFunc& mgd, const std::string& name, cFlow flow, const cNames& names,
            errReport& rpt);

        const std::vector<conversion>& getParams() const;
        const conversion& getRet() const;
        const nativeCall& getNative() const;

    private:
        /** @param to its marshaler is nullptr if it fails. */
        void _match(conversion& to, cFlow flow, const std::string& param, const node& src, const cNames& names,
            errReport& rpt) const;

    private:
        std::vector<conversion> _params;
        conversion _ret;
        nativeCall _native;
    };
} // namespace by
