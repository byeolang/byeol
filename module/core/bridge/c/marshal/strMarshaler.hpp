/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief `const char*` ↔ `str`
     */
    class _nout strMarshaler: public cMarshaler {
        BY(ME(strMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        std::string getFit(const cType& type, cFlow flow) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
        str toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const override;

    protected:
        /** @return whether @p elem is a character that this handles. */
        virtual nbool _isChar(const cType& elem) const;
        /** @return an address which is valid until the call ends. */
        virtual const void* _toAddr(const std::string& val, cCall& call) const;
        virtual std::string _toStr(const void* addr) const;
    };
} // namespace by
