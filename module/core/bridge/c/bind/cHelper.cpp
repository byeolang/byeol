#include "core/bridge/c/bind/cHelper.hpp"
#include "core/ast/args.hpp"
#include "core/ast/node.inl"
#include "core/ast/params.hpp"
#include "core/bridge/c/bind/cBinding.hpp"
#include "core/bridge/c/bind/cMemory.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/marshal/structMarshaler.hpp"
#include "core/builtin/ctype/cPtr.hpp"
#include "core/builtin/scalar.hpp"

namespace by {

    BY(DEF_ME(cHelper))

    namespace {
        const cType* _getStruct(const obj& it) {
            const cType* ret = cBinding::get(it) TO(getRepresent());
            WHEN(!ret || !ret->getNative().isValid()) .exErr(C_NOT_LINKED, it.getType().getName()).ret(nullptr);
            return ret;
        }

        str _isNulHandle(obj& it, const args&) {
            const cMemory* mem = cMemory::get(it);
            return new nBool(!mem || !mem->getAddr());
        }

        str _isNulStruct(obj& it, const args&) {
            const cMemory* mem = cMemory::get(it);
            return new nBool(mem && mem->isNul());
        }

        str _getHandle(obj& it, const args&) {
            const cMemory* mem = cMemory::get(it);
            return new cPtr(mem ? mem->getAddr() : nullptr);
        }

        str _getPtrOfStruct(obj& it, const args&) {
            const cType& type = _getStruct(it) OR.ret(str());
            cCall call;
            WHEN(!structMarshaler::push(type, it, call)) .ret(str());
            return new cPtr(cMemory::of(it).getAddr());
        }

        str _sync(obj& it, const args&) {
            const cType& type = _getStruct(it) OR.ret(str());
            cCall call;
            WHEN(!structMarshaler::pull(type, it, call, true)) .ret(str());
            return nVoid::singleton();
        }

        str _setHandle(obj& it, const args& a) {
            const cPtr& addr = a[0].cast<cPtr>() OR.ret(str());
            cMemory::of(it).bind(addr.get());
            return nVoid::singleton();
        }

        str _setStruct(obj& it, const args& a) {
            WHEN(!_getStruct(it) || !_setHandle(it, a)) .ret(str());
            return _sync(it, a);
        }

        str _getSize(obj& it, const args&) {
            const cType& type = _getStruct(it) OR.ret(str());
            return new nInt(type.getNative().getSize());
        }
    } // namespace

    me::cHelper(const std::string& name, const params& ps, const node& ret, const body& onEval):
        _type(name, ttype<baseFunc>::get(), ps, false, &ret), _onEval(onEval) {}

    const ntype& me::getType() const { return _type; }

    const baseObj& me::getOrigin() const {
        static obj inner;
        return inner;
    }

    str me::eval(const args& a) {
        obj& it = a.getMe() TO(template cast<obj>()) OR.ret(str());
        tmay<args> evaluated = a.evalAll(getParams()) OR.ret(str());
        return _onEval(it, *evaluated);
    }

    void me::addForHandle(obj& def) {
        _add(def, *new me("isNul", params(), *new nBool(), _isNulHandle));
        _add(def, *new me("getPtr", params(), *new cPtr(), _getHandle));
        _add(def, *new me("setPtr", params(*new param("addr", *new cPtr())), *new nVoid(), _setHandle));
    }

    void me::addForStruct(obj& def) {
        _add(def, *new me("isNul", params(), *new nBool(), _isNulStruct));
        _add(def, *new me("getPtr", params(), *new cPtr(), _getPtrOfStruct));
        _add(def, *new me("setPtr", params(*new param("addr", *new cPtr())), *new nVoid(), _setStruct));
        _add(def, *new me("sync", params(), *new nVoid(), _sync));
        _add(def, *new me("getSize", params(), *new nInt(), _getSize));
    }

    void me::_add(obj& def, me& new1) {
        str life(new1);
        const std::string& name = new1.getType().getName();
        if(!def.sub(name)) def.getShares().add(name, new1);
    }
} // namespace by
