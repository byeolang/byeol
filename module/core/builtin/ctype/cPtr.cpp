#include "core/builtin/ctype/cPtr.hpp"
#include "core/builtin/scalar.hpp"
#include "core/bridge/cpp/tbridger.hpp"
#include <cstring>

namespace by {

    BY(DEF_ME(cPtr))

    const std::string& me::wType::getName() const {
        static std::string inner("ctype.ptr");
        return inner;
    }

    namespace {
        struct ptrAsStr: public tas<nStr, cPtr> {
            typedef tas<nStr, cPtr> __superPtrAsStr;
            BY(CLASS(ptrAsStr, __superPtrAsStr))

        protected:
            str _onAs(const cPtr& me, const type& to) const override {
                nchar buf[32];
                snprintf(buf, sizeof(buf), "0x%llx", (unsigned long long) (uintptr_t) me.get());
                return new nStr(buf);
            }
        };
    } // namespace

    const ases& me::wType::_getAses() const {
        static ases inner(*new ptrAsStr());
        return inner;
    }

    me::cPtr(void* addr): _addr(addr) {}

    me::cPtr(const cInt64& addr): _addr((void*) (intptr_t) addr.get()) {}

    void* me::get() const { return _addr; }

    nbool me::isNul() const { return !_addr; }

    cInt64 me::getAddr() const { return cInt64((int64_t) (intptr_t) _addr); }

    std::string me::toStr() const {
        WHEN(isNul()) .exErr(NUL_PTR, "toStr").ret(std::string());
        return std::string((const nchar*) _addr);
    }

    std::string me::toStr(nint len) const {
        WHEN(isNul()) .exErr(NUL_PTR, "toStr").ret(std::string());
        WHEN(len < 0) .exErr(NEGATIVE_LEN, len).ret(std::string());
        return std::string((const nchar*) _addr, len);
    }

    nByte me::getByte(nint idx) const { return nByte(_read<nuchar>(idx)); }

    nint me::getInt(nint idx) const { return _read<int32_t>(idx); }

    nflt me::getFlt(nint idx) const { return _read<float>(idx); }

    cInt64 me::getInt64(nint idx) const { return cInt64(_read<int64_t>(idx)); }

    cFloat64 me::getFloat64(nint idx) const { return cFloat64(_read<double>(idx)); }

    me me::getPtr(nint idx) const { return me(_read<void*>(idx)); }

    void me::setByte(nint idx, const nByte& val) const { _write(idx, val.get()); }

    void me::setInt(nint idx, nint val) const { _write(idx, (int32_t) val); }

    void me::setFlt(nint idx, nflt val) const { _write(idx, (float) val); }

    void me::setInt64(nint idx, const cInt64& val) const { _write(idx, val.get()); }

    void me::setFloat64(nint idx, const cFloat64& val) const { _write(idx, val.get()); }

    void me::setPtr(nint idx, const cPtr& val) const { _write(idx, val.get()); }

    const baseObj& me::getOrigin() const {
        static tbaseObjOrigin<me> org(tbridger<me>::ctor()
                                          .ctor<cInt64>()
                                          .ctor<me>()
                                          .func("isNul", &me::isNul)
                                          .func("getAddr", &me::getAddr)
                                          .func<std::string>("toStr", &me::toStr)
                                          .func<std::string, nint>("toStr", &me::toStr)
                                          .func("getByte", &me::getByte)
                                          .func("getInt", &me::getInt)
                                          .func("getFlt", &me::getFlt)
                                          .func("getInt64", &me::getInt64)
                                          .func("getFloat64", &me::getFloat64)
                                          .func("getPtr", &me::getPtr)
                                          .func("setByte", &me::setByte)
                                          .func("setInt", &me::setInt)
                                          .func("setFlt", &me::setFlt)
                                          .func("setInt64", &me::setInt64)
                                          .func("setFloat64", &me::setFloat64)
                                          .func("setPtr", &me::setPtr)
                                          .subs());
        const baseObj& supers = super::getOrigin();
        return &supers == this ? org : supers;
    }

    nbool me::_onSame(const typeProvidable& rhs) const { return _addr == ((const me&) rhs)._addr; }

    template <typename T> T me::_read(nint idx) const {
        T ret = T();
        WHEN(isNul()) .exErr(NUL_PTR, "read").ret(ret);
        // it may not be aligned.
        memcpy(&ret, (const nchar*) _addr + (ptrdiff_t) idx * (ptrdiff_t) sizeof(T), sizeof(T));
        return ret;
    }

    template <typename T> void me::_write(nint idx, T val) const {
        WHEN(isNul()) .exErr(NUL_PTR, "write").ret();
        memcpy((nchar*) _addr + (ptrdiff_t) idx * (ptrdiff_t) sizeof(T), &val, sizeof(T));
    }
} // namespace by
