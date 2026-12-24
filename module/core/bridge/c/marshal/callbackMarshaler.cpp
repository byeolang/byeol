#include "core/bridge/c/marshal/callbackMarshaler.hpp"
#include "core/ast/closure.hpp"
#include "core/ast/func.hpp"
#include "core/bridge/c/bind/cBinding.hpp"
#include "core/bridge/c/bind/cCallback.hpp"
#include "core/bridge/c/type/cPtrType.hpp"

namespace by {

    BY(DEF_ME(callbackMarshaler))

    namespace {
        const cFuncType* _getFunc(const cType& type) { return ((const cPtrType&) type).getPointee().cast<cFuncType>(); }
    }

    nbool me::isMatch(const cType& type, const node& mgd, cFlow flow) const {
        return flow != FROM_C && _getFunc(type) && mgd.isSub<baseFunc>();
    }

    nbool me::verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const {
        const closure* cast = mgd.cast<closure>();
        const baseFunc& func = cast ? cast->getFunc() : (const baseFunc&) mgd;
        const std::string& name = func.getSrc().getName();
        const cType* rep = cBinding::get(func) TO(getRepresent());
        WHEN(rep && !rep->isSame(type))
            .exErr(func, C_CALLBACK_NOT_MATCH, rpt, name, rep->toStr(), type.toStr()).ret(false);
        return cSignature().link(*_getFunc(type), func, name, FROM_C, names, rpt);
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall&) const {
        const closure& cast = val.cast<closure>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        const func* mgd = cast.getFunc().cast<func>();
        WHEN(mgd && mgd->isAbstract()) .ret(true); // the type itself means NULL.

        cCallback& callback = cCallback::of(cast, *_getFunc(type)) OR.ret(false);
        *(void**) to = callback.getAddr();
        return true;
    }

    str me::update(const cType&, node& old, const void*, cCall&) const { return old; } // byeol doesn't know what C set.
} // namespace by
