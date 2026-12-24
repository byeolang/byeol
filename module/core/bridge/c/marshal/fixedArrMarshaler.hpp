/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief `int nums[4]` of a struct ↔ an array of byeol
     */
    class _nout fixedArrMarshaler: public cMarshaler {
        BY(ME(fixedArrMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        std::string getFit(const cType& type, cFlow flow) const override;
        nbool verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
        str toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const override;
    };
} // namespace by
