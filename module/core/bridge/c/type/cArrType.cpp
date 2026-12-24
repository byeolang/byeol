#include "core/bridge/c/type/cArrType.hpp"
#include "core/bridge/c/marshal/fixedArrMarshaler.hpp"
#include "core/bridge/c/marshal/fixedStrMarshaler.hpp"
#include "core/bridge/c/type/cPtrType.hpp"

namespace by {

    BY(DEF_ME(cArrType))

    me::cArrType(const cType& elem, ncnt len): _elem(elem), _len(len) {}

    const cType& me::getElem() const { return *_elem; }

    ncnt me::len() const { return _len; }

    std::string me::toStr() const { return _elem->toStr() + "[" + std::to_string(_len) + "]"; }

    nativeType me::getNative() const {
        // C passes it as a struct which has the same count of fields.
        return nativeType::makeStruct(std::vector<nativeType>(_len, _elem->getNative()));
    }

    void me::eachPart(ncnt at, const std::function<void(ncnt at, ncnt len)>& func) const {
        if(_elem->isBytes()) { // a string changes as a whole.
            super::eachPart(at, func);
            return;
        }

        ncnt size = _elem->getNative().getSize();
        for(ncnt n = 0; n < _len; n++)
            _elem->eachPart(at + n * size, func);
    }

    tstr<cType> me::resolve(const cNames& names) const { return new me(*_elem->resolve(names), _len); }

    tstr<cType> me::toParam(nbool isConst) const { return new cPtrType(*_elem, isConst); }

    nbool me::isSame(const cType& rhs) const {
        const me& cast = rhs.cast<me>() OR.ret(false);
        return _len == cast._len && _elem->isSame(*cast._elem);
    }

    std::string me::_findUnknown(std::set<std::string>& seen) const { return _elem->_findUnknown(seen); }

    const cMarshalers& me::_getMarshalers() const {
        static fixedStrMarshaler aStr;
        static fixedArrMarshaler aArr;
        static cMarshalers inner = {&aStr, &aArr};
        return inner;
    }
} // namespace by
