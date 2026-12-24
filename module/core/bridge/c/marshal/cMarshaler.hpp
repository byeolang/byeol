/// @file
#pragma once

#include "core/bridge/c/cType.hpp"

namespace by {

    class cCall;
    class cNames;
    class errReport;

    /** @ingroup core
     *  @brief converts between one kind of type of byeol and one kind of type of C
     *  @details it holds no state, so every @ref cType shares the same instances. each @ref cType lists marshalers
     *  that suit it, and the first one whose @ref isMatch() is true does the work.
     */
    class _nout cMarshaler {
        BY(ME(cMarshaler))

    public:
        virtual ~cMarshaler() = default;

    public:
        /** @param mgd the type of byeol, not a value. */
        virtual nbool isMatch(const cType& type, const node& mgd, cFlow flow) const = 0;

        /** @return the name of the type of byeol to recommend for @p type, or empty. */
        virtual std::string getFit(const cType& type, cFlow flow) const;

        /**
         * @brief checks details after @ref isMatch() passed, like fields of a struct
         * @return false if it has a mistake. reasons are added to @p rpt.
         */
        virtual nbool verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const;

        /**
         * @brief writes a value of byeol to the memory of C
         * @param to has the size of @p type, and is filled with 0.
         * @return false if it fails. an exception has been added then.
         */
        virtual nbool toNative(const cType& type, node& val, void* to, cCall& call) const = 0;

        /**
         * @brief makes a value of byeol from the memory of C
         * @param mgd the type of byeol, which passed @ref isMatch().
         * @remark no need to override if it matches only @ref TO_C.
         * @return null if it fails. an exception has been added then.
         */
        virtual str toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const;

        /**
         * @brief reads a value again, which was in the memory of C before
         * @return what should replace @p old. it's @p old itself if it's updated in flow.
         */
        virtual str update(const cType& type, node& old, const void* from, cCall& call) const;
    };
} // namespace by
