/// @file
#pragma once

#include "core/ast/baseObj.hpp"
#include "core/builtin/ctype/cFloat64.hpp"
#include "core/builtin/ctype/cInt64.hpp"
#include "core/builtin/scalar/nByte.hpp"

namespace by {

    /** @ingroup core
     *  @brief an address which C gave
     *  @details it doesn't know what is there, how long it is, or whether it's still alive. so reading through it is
     *  as dangerous as C. prefer binding a type with `:c` if there is a declaration of it.
     */
    class _nout cPtr: public baseObj {
        class _nout wType: public ntype {
        public:
            const std::string& getName() const override;

        protected:
            const ases& _getAses() const override;
        };
        BY(CLASS(cPtr, baseObj, wType))

    public:
        cPtr(void* addr = nullptr);
        cPtr(const cInt64& addr);

    public:
        void* get() const;
        nbool isNul() const;
        cInt64 getAddr() const;

        /** @brief reads chars until it finds 0. */
        std::string toStr() const;
        std::string toStr(nint len) const;

        // reads an element, regarding this as an array of the type:
        nByte getByte(nint idx) const;
        nint getInt(nint idx) const;
        nflt getFlt(nint idx) const;
        cInt64 getInt64(nint idx) const;
        cFloat64 getFloat64(nint idx) const;
        cPtr getPtr(nint idx) const;

        // writes an element in the same way:
        void setByte(nint idx, const nByte& val) const;
        void setInt(nint idx, nint val) const;
        void setFlt(nint idx, nflt val) const;
        void setInt64(nint idx, const cInt64& val) const;
        void setFloat64(nint idx, const cFloat64& val) const;
        void setPtr(nint idx, const cPtr& val) const;

        const baseObj& getOrigin() const override;

    protected:
        nbool _onSame(const typeProvidable& rhs) const override;

    private:
        template <typename T> T _read(nint idx) const;
        template <typename T> void _write(nint idx, T val) const;

    private:
        void* _addr;
    };
} // namespace by
