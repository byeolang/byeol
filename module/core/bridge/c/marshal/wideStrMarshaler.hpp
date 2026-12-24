/// @file
#pragma once

#include "core/bridge/c/marshal/strMarshaler.hpp"

namespace by {

    /** @ingroup core
     *  @brief `const wchar_t*` ↔ `str`
     */
    class _nout wideStrMarshaler: public strMarshaler {
        BY(ME(wideStrMarshaler, strMarshaler))

    protected:
        nbool _isChar(const cType& elem) const override;
        const void* _toAddr(const std::string& val, cCall& call) const override;
        std::string _toStr(const void* addr) const override;
    };
} // namespace by
