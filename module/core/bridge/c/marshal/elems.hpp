/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    class arr;
    class cCall;
    class errReport;

    /** @ingroup core
     *  @brief converts elements of an array at once
     */
    struct _nout elems {
        /** @return the type of elements of @p mgd, or nullptr if it's not an array. */
        static str getType(const node& mgd);

        static nbool verify(const cType& elem, cFlow flow, const node& mgd, const cNames& names, errReport& rpt);
        static nbool toNative(const cType& elem, cFlow flow, arr& from, void* to, cCall& call);
        /** @brief reads every element again. */
        static nbool update(const cType& elem, cFlow flow, const void* from, ncnt len, arr& to, cCall& call);
    };
} // namespace by
