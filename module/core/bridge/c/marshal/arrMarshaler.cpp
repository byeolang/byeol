#include "core/bridge/c/marshal/arrMarshaler.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/marshal/elems.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/builtin/container/mgd/arr.hpp"

namespace by {

    BY(DEF_ME(arrMarshaler))

    namespace {
        // C can change elements if it didn't promise `const`. elements go both ways then.
        cFlow _getElemFlow(const cType& type) { return ((const cPtrType&) type).isConst() ? TO_C : BOTH_WAYS; }

        const cType& _getElem(const cType& type) { return ((const cPtrType&) type).getPointee(); }
    } // namespace

    nbool me::isMatch(const cType& type, const node& mgd, cFlow flow) const {
        WHEN(flow != TO_C) .ret(false);
        str elem = elems::getType(mgd) OR.ret(false);
        return _getElem(type).getMarshaler(*elem, _getElemFlow(type)) != nullptr;
    }

    std::string me::getFit(const cType& type, cFlow flow) const {
        WHEN(flow != TO_C) .ret("");
        std::string elem = _getElem(type).getFit(_getElemFlow(type));
        return elem.empty() ? "" : elem + "[]";
    }

    nbool me::verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const {
        return elems::verify(_getElem(type), _getElemFlow(type), mgd, names, rpt);
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall& call) const {
        arr& cast = val.cast<arr>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        const cType& elem = _getElem(type);
        cFlow flow = _getElemFlow(type);
        ncnt len = cast.len();
        void* mem = call.alloc((size_t) len * elem.getNative().getSize());
        WHEN(!elems::toNative(elem, flow, cast, mem, call)) .ret(false);

        *(void**) to = mem;
        if(flow == BOTH_WAYS)
            call.addAfter(
                [&elem, &cast, &call, flow, mem, len]() { return elems::update(elem, flow, mem, len, cast, call); });
        return true;
    }
} // namespace by
