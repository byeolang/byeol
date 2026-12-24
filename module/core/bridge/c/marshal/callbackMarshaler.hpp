/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief a pointer to a function ← a function of byeol
     */
    class _nout callbackMarshaler: public cMarshaler {
        BY(ME(callbackMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        nbool verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
        str update(const cType& type, node& old, const void* from, cCall& call) const override;
    };
} // namespace by
