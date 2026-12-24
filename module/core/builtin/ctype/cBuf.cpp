#include "core/builtin/ctype/cBuf.hpp"
#include "core/builtin/scalar.hpp"
#include "core/bridge/cpp/tbridger.hpp"
#include <algorithm>

namespace by {

    BY(DEF_ME(cBuf))

    const std::string& me::wType::getName() const {
        static std::string inner("ctype.buf");
        return inner;
    }

    me::cBuf(nint len) {
        if(len < 0) BY_WHEN.exErr(NEGATIVE_LEN, len);
        _bytes.resize(len < 0 ? 0 : len);
    }

    me::cBuf(const std::string& text): _bytes(text.begin(), text.end()) { _bytes.push_back(0); }

    void* me::get() const { return (void*) _bytes.data(); }

    ncnt me::len() const { return (ncnt) _bytes.size(); }

    cPtr me::getPtr() const { return cPtr(get()); }

    nByte me::get(nint idx) const { return nByte(_checkIdx(idx) ? _bytes[idx] : 0); }

    nbool me::set(nint idx, const nByte& val) {
        WHEN(!_checkIdx(idx)) .ret(false);
        _bytes[idx] = val.get();
        return true;
    }

    std::string me::toStr() const { return std::string(_bytes.begin(), std::find(_bytes.begin(), _bytes.end(), 0)); }

    std::string me::toStr(nint len) const {
        WHEN(len < 0) .exErr(NEGATIVE_LEN, len).ret(std::string());
        WHEN(len > me::len()) .exErr(OUT_OF_RANGE, len, me::len()).ret(std::string());
        return std::string(_bytes.begin(), _bytes.begin() + len);
    }

    const baseObj& me::getOrigin() const {
        static tbaseObjOrigin<me> org(tbridger<me>::ctor()
                                          .ctor<nint>()
                                          .ctor<std::string>()
                                          .ctor<me>()
                                          .func("len", &me::len)
                                          .func("getPtr", &me::getPtr)
                                          .func<nByte, nint>(func::GETTER_NAME, &me::get)
                                          .func<nbool, nint, const nByte&>(func::SETTER_NAME, &me::set)
                                          .func<std::string>("toStr", &me::toStr)
                                          .func<std::string, nint>("toStr", &me::toStr)
                                          .subs());
        const baseObj& supers = super::getOrigin();
        return &supers == this ? org : supers;
    }

    nbool me::_checkIdx(nint idx) const {
        WHEN(idx < 0 || idx >= len()) .exErr(OUT_OF_RANGE, idx, len()).ret(false);
        return true;
    }
} // namespace by
