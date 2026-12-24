/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief `char name[32]` of a struct ↔ `str`
     */
    class _nout fixedStrMarshaler: public cMarshaler {
        BY(ME(fixedStrMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        std::string getFit(const cType& type, cFlow flow) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
        str toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const override;
    };
} // namespace by
