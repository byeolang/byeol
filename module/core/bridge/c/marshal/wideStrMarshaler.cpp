#include "core/bridge/c/marshal/wideStrMarshaler.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/type/tcScalarType.hpp"
#include <cstring>

namespace by {

    BY(DEF_ME(wideStrMarshaler))

    nbool me::_isChar(const cType& elem) const { return elem.isSub<tcScalarType<wchar_t>>(); }

    const void* me::_toAddr(const std::string& val, cCall& call) const {
        std::wstring wide = wideStr::toWide(val);
        void* ret = call.alloc((wide.size() + 1) * sizeof(wchar_t));
        memcpy(ret, wide.c_str(), wide.size() * sizeof(wchar_t));
        return ret;
    }

    std::string me::_toStr(const void* addr) const { return wideStr::toUtf8((const wchar_t*) addr); }
} // namespace by
