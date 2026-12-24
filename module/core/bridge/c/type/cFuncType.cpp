#include "core/bridge/c/type/cFuncType.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/bridge/c/type/cVoidType.hpp"

namespace by {

    BY(DEF_ME(cFuncType))

    me::cFuncType(const cType& ret, const cDecls& params, nbool isVariadic):
        _ret(ret), _params(params), _isVariadic(isVariadic) {}

    const cType& me::getRet() const { return *_ret; }

    const cDecls& me::getParams() const { return _params; }

    nbool me::isVariadic() const { return _isVariadic; }

    std::string me::toStr() const { return toStr(""); }

    std::string me::toStr(const std::string& middle) const {
        std::string ps;
        for(const cDecl& e: _params)
            ps += (ps.empty() ? "" : ", ") + e.type->toStr();
        if(_isVariadic) ps += ", ...";
        return _ret->toStr() + " " + middle + "(" + (ps.empty() ? "void" : ps) + ")";
    }

    tstr<cType> me::resolve(const cNames& names) const {
        cDecls ps = _params;
        for(cDecl& e: ps)
            e.type = e.type->resolve(names)->toParam(e.isConst);
        nbool isEmpty = ps.size() == 1 && ps[0].type->isSub<cVoidType>(); // like `int f(VOID)`.
        if(isEmpty) ps.clear();
        return new me(*_ret->resolve(names), ps, _isVariadic);
    }

    tstr<cType> me::toParam(nbool isConst) const { return new cPtrType(*this, false); }

    nbool me::isSame(const cType& rhs) const {
        const me& cast = rhs.cast<me>() OR.ret(false);
        WHEN(_isVariadic != cast._isVariadic || _params.size() != cast._params.size()) .ret(false);
        for(size_t n = 0; n < _params.size(); n++)
            WHEN(!_params[n].type->isSame(*cast._params[n].type)) .ret(false);
        return _ret->isSame(*cast._ret);
    }

    std::string me::_findUnknown(std::set<std::string>& seen) const {
        std::string ret = _ret->_findUnknown(seen);
        for(const cDecl& e: _params)
            if(ret.empty()) ret = e.type->_findUnknown(seen);
        return ret;
    }
} // namespace by
