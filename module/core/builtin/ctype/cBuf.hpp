/// @file
#pragma once

#include "core/builtin/ctype/cPtr.hpp"

namespace by {

    /** @ingroup core
     *  @brief bytes which C can write to, like `char buf[256]`
     *  @details the address doesn't change as long as this lives, so C may keep it for a while.
     */
    class _nout cBuf: public baseObj {
        class _nout wType: public ntype {
        public:
            const std::string& getName() const override;
        };
        BY(CLASS(cBuf, baseObj, wType))

    public:
        /** @param len count of bytes. all of them are 0 at first. */
        cBuf(nint len = 0);
        /** @brief has a copy of @p text and 0 after it. */
        cBuf(const std::string& text);

    public:
        void* get() const;
        ncnt len() const;
        cPtr getPtr() const;
        nByte get(nint idx) const;
        nbool set(nint idx, const nByte& val);

        /** @brief takes chars until it finds 0 or reaches to the end. */
        std::string toStr() const;
        std::string toStr(nint len) const;

        const baseObj& getOrigin() const override;

    private:
        nbool _checkIdx(nint idx) const;

    private:
        std::vector<nuchar> _bytes;
    };
} // namespace by
