/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief an address of bytes ← `ctype.buf`
     */
    class _nout bufMarshaler: public cMarshaler {
        BY(ME(bufMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        std::string getFit(const cType& type, cFlow flow) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
    };
} // namespace by
