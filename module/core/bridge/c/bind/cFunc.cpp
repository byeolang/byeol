#include "core/bridge/c/bind/cFunc.hpp"
#include "core/ast/args.hpp"
#include "core/ast/func.hpp"
#include "core/bridge/c/bind/cBinding.hpp"
#include "core/bridge/c/bind/cCallback.hpp"
#include "core/bridge/c/bind/cLib.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/marshal/cMarshaler.hpp"
#include "core/frame/thread.hpp"
#include "core/type/typeMaker.hpp"
#include "core/worker/visitor/visitor.hpp"

namespace by {

    BY(DEF_ME(cFunc), DEF_VISIT())

    me::cFunc(const func& mgd, const std::string& name, const cFuncType& type):
        super(mgd.getModifier()),
        _type(typeMaker::make<me>(mgd.getParams(), mgd.getRet())),
        _name(name),
        _cType(type),
        _addr(nullptr) {
        _setSrc(mgd.getSrc());
    }

    const ntype& me::getType() const { return _type; }

    const baseObj& me::getOrigin() const { return *_org; }

    nbool me::link(errReport& rpt) {
        WHEN(_addr) .ret(true);
        WHEN(!nativeCall::isSupported()) .exErr(*this, C_NOT_SUPPORTED, rpt).ret(false);

        WHEN(!_org) .exErr(*this, C_FUNC_WITHOUT_LIB, rpt, _name).ret(false); // it's inside of a function.

        const cNames& names = _makeNames();
        tstr<cType> resolved = _cType->resolve(names);
        const std::string& unknown = resolved->getUnknown();
        WHEN(!unknown.empty()) .exErr(*this, C_UNKNOWN_TYPE, rpt, unknown).ret(false);

        // checks the library as well to report all mistakes at once.
        nbool isMatched = _sign.link(*resolved->cast<cFuncType>(), *this, _name, TO_C, names, rpt);
        void* addr = _findAddr(rpt);
        if(isMatched) _addr = addr;
        return _addr != nullptr;
    }

    cNames me::_makeNames() const {
        // types which have been bound to byeol can be written in C too.
        std::vector<const node*> users = {_org.get()};
        auto addBound = [&](const std::string&, const node& e) {
            if(cBinding::get(e)) users.push_back(&e);
            return true;
        };
        _org->getOwns().each(addBound);
        _org->getShares().getContainer().each(addBound);
        std::vector<str> types; // keeps them alive.
        for(const param& p: getParams())
            types.push_back(p.getOrigin().as<node>());
        types.push_back(getRet() TO(template as<node>()));
        for(const str& e: types)
            if(e) users.push_back(e.get());
        return cBinding::resolveAll(users);
    }

    void* me::_findAddr(errReport& rpt) const {
        cLib& lib = cLib::get(*_org) OR.exErr(*this, C_FUNC_WITHOUT_LIB, rpt, _name).ret(nullptr);
        WHEN(!lib.load(rpt)) .ret(nullptr);

        void* ret = lib.find(_name);
        WHEN(!ret) .exErr(*this, C_FUNC_NOT_FOUND, rpt, lib.getName(), _name).ret(nullptr);
        return ret;
    }

    str me::eval(const args& a) {
        errReport& ex = thread::get().getEx();
        nidx exN = ex.len() - 1;
        tmay<args> evaluated = a.evalAll(getParams()) OR.ret(str());

        str ret = link(ex) ? _call(*evaluated) : str();
        WHEN(ex.inErr(NOT_SPECIFIED, exN)) .ret(*ex.last());
        return ret;
    }

    str me::_call(args& a) const {
        cCall call;
        const auto& ps = _sign.getParams();
        std::vector<void*> mems;
        for(size_t n = 0; n < ps.size(); n++) {
            mems.push_back(call.alloc(ps[n].type->getNative().getSize()));
            WHEN(!ps[n].marshaler->toNative(*ps[n].type, a[n], mems[n], call))
                .exErr(*this, C_ARG_FAILED, getParams()[n].getName(), _name).ret(str());
        }

        const auto& from = _sign.getRet();
        void* ret = call.alloc(from.type->getNative().getSize());
        nbool isOk = call.run(_sign.getNative(), _addr, ret, mems.data());
        // what C wrote to arguments is valid, even if the returned value isn't.
        isOk = call.runAfters() && isOk;
        cCallback::reportWrongThread();
        WHEN(!isOk) .ret(str());
        str res = from.marshaler->toMgd(*from.type, *from.mgd, ret, call);
        if(!res) BY_WHEN.exErr(*this, C_RET_FAILED, _name);
        return res;
    }

    void me::onCloneDeep(const clonable& from) {
        const me& rhs = (const me&) from;
        _type.onCloneDeep(rhs._type);
        _addr = nullptr; // types can be changed.
    }
} // namespace by
