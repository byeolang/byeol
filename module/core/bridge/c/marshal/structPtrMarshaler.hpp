/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief a pointer to a struct ↔ `def` with `:c`
     *  @details if C gave the address, it isn't read again after a call because the call may have released it. `sync()`
     *  of the object reads it.
     */
    class _nout structPtrMarshaler: public cMarshaler {
        BY(ME(structPtrMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        nbool verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
        str toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const override;
    };
} // namespace by
