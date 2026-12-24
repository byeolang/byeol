#include "core/bridge/c/marshal/handleMarshaler.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/bind/cBinding.hpp"
#include "core/bridge/c/bind/cMemory.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/marshal/structMarshaler.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/bridge/c/type/cVoidType.hpp"

namespace by {

    BY(DEF_ME(handleMarshaler))

    namespace {
        /** @return the pointer that @p mgd holds, or null if it isn't a handle. */
        tstr<cType> _getHandle(const node& mgd) {
            WHEN(!mgd.isSub<obj>()) .ret(tstr<cType>()); // a function can be bound too.
            const cType& type = cBinding::get(mgd) TO(getRepresent()) OR.ret(tstr<cType>());
            return type.toHandle();
        }

        /** @return whether @p type is where C writes a handle to, like `sqlite3**`. */
        nbool _isOut(const cType& type, const cType& handle) {
            const cPtrType& cast = (const cPtrType&) type;
            return !cast.isConst() && cast.getPointee().isSame(handle);
        }
    } // namespace

    nbool me::isMatch(const cType& type, const node& mgd, cFlow flow) const {
        tstr<cType> handle = _getHandle(mgd) OR.ret(false);
        WHEN(type.isSame(*handle)) .ret(true);
        return flow == TO_C && (_isOut(type, *handle) || ((const cPtrType&) type).getPointee().isSub<cVoidType>());
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall& call) const {
        tstr<cType> handle = _getHandle(val);
        obj* cast = val.cast<obj>();
        WHEN(!handle || !cast) .exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);

        const cMemory* mem = cMemory::get(*cast);
        void* addr = mem ? mem->getAddr() : nullptr;
        if(type.isSame(*handle) || !_isOut(type, *handle)) {
            *(void**) to = addr;
            return true;
        }

        void** slot = (void**) call.alloc(sizeof(void*));
        *slot = addr;
        *(void***) to = slot;
        call.addAfter([slot, cast]() {
            cMemory::of(*cast).bind(*slot);
            return true;
        });
        return true;
    }

    str me::toMgd(const cType&, const node& mgd, const void* from, cCall&) const {
        str ret = structMarshaler::make(mgd) OR.ret(str());
        cMemory::of(*ret->cast<obj>()).bind(*(void* const*) from);
        return ret;
    }
} // namespace by
