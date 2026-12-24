/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"

namespace by {

    class obj;

    /** @ingroup core
     *  @brief a struct ↔ `def` with `:c`
     *  @details fields of the object are ordinary values of byeol. they are copied at the moment when C is called and
     *  when it returns, so values which C changes in the meantime aren't seen until then.
     */
    class _nout structMarshaler: public cMarshaler {
        BY(ME(structMarshaler, cMarshaler))

    public:
        nbool isMatch(const cType& type, const node& mgd, cFlow flow) const override;
        nbool verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const override;
        nbool toNative(const cType& type, node& val, void* to, cCall& call) const override;
        str update(const cType& type, node& old, const void* from, cCall& call) const override;
        str toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const override;

        /** @brief writes fields which byeol changed since the last time to the memory that @p it stands for. */
        static nbool push(const cType& type, obj& it, cCall& call);
        /** @brief reads fields which C changed since the last time.
         *  @param isForced reads every field. what byeol changed is lost. */
        static nbool pull(const cType& type, obj& it, cCall& call, nbool isForced = false);
        /** @return an object of the same type as @p mgd. its constructor isn't called. */
        static str make(const node& mgd);

    private:
        static nbool _write(const cType& type, obj& from, void* to, cCall& call);
        static nbool _readField(const cDecl& field, obj& to, const void* from, cCall& call);
    };
} // namespace by
