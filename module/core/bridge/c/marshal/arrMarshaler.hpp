/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief an address of elements ← an array of byeol
     *  @details elements are copied to C. they are copied back after the call unless C promised `const`.
     */
    class _nout arrMarshaler: public cMarshaler {
        BY(ME(arrMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        std::string getFit(const cType& type, cFlow flow) const override;
        nbool verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
    };
} // namespace by
