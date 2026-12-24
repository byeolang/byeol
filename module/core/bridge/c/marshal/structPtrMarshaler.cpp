#include "core/bridge/c/marshal/structPtrMarshaler.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/bind/cMemory.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/marshal/structMarshaler.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/bridge/c/type/cStructType.hpp"

namespace by {

    BY(DEF_ME(structPtrMarshaler))

    namespace {
        const structMarshaler inner;

        const cType& _getStruct(const cType& type) { return ((const cPtrType&) type).getPointee(); }
    } // namespace

    nbool me::isMatch(const cType& type, const node& mgd, cFlow flow) const {
        const cType& to = _getStruct(type);
        return flow != BOTH_WAYS && to.isSub<cStructType>() && inner.isMatch(to, mgd, flow);
    }

    nbool me::verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const {
        return inner.verify(_getStruct(type), mgd, names, rpt);
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall& call) const {
        obj& cast = val.cast<obj>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        cMemory& mem = cMemory::of(cast);
        const cType& aStruct = _getStruct(type);
        WHEN(!structMarshaler::push(aStruct, cast, call)) .ret(false);

        *(void**) to = mem.getAddr();
        if(mem.isOwned() && !((const cPtrType&) type).isConst())
            call.addAfter([&aStruct, &cast, &call]() { return structMarshaler::pull(aStruct, cast, call); });
        return true;
    }

    str me::toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const {
        str ret = structMarshaler::make(mgd) OR.ret(str());
        obj& cast = *ret->cast<obj>();
        void* addr = *(void* const*) from;
        cMemory::of(cast).bind(addr);
        const cType& aStruct = _getStruct(type);
        WHEN(addr && !structMarshaler::pull(aStruct, cast, call)) .ret(str());

        // a callback can answer to C by changing the struct it got.
        if(addr && !((const cPtrType&) type).isConst())
            call.addAfter([&aStruct, ret, &call]() { return structMarshaler::push(aStruct, (obj&) *ret, call); });
        return ret;
    }
} // namespace by
