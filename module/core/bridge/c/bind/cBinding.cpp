#include "core/bridge/c/bind/cBinding.hpp"
#include "core/ast/closure.hpp"
#include "core/ast/node.inl"
#include "core/ast/func.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/bind/cLib.hpp"
#include "core/bridge/c/marshal/cMarshaler.hpp"
#include "core/bridge/c/marshal/elems.hpp"
#include "core/bridge/c/type/cStructType.hpp"
#include <algorithm>

namespace by {

    BY(DEF_ME(cBinding))

    namespace {
        const std::string NAME = "@c"; // nobody can refer to it, because it isn't an identifier.
    } // namespace

    const std::string& me::wType::getName() const { return NAME; }

    me* me::get(const node& def) { return ((node&) def).sub<me>(NAME); }

    void me::attach(node& def, const cDecls& decls) {
        obj* cast = def.cast<obj>();
        me* it = get(def);
        if(!it) {
            it = new me();
            it->_name = def.getType().getName();
            (cast ? cast->getShares() : def.subs()).add(NAME, *it);
        }

        it->_decls.insert(it->_decls.end(), decls.begin(), decls.end());
        it->_names.add(decls);
        it->_rep.bind(it->_findRepresent());
        const cType* rep = it->getRepresent();
        if(rep && cast && !cLib::get(def)) rep->addHelpers(*cast);
    }

    cNames me::resolveAll(const std::vector<const node*>& mgds) {
        std::vector<me*> bindings;
        std::vector<str> seen;
        for(const node* e: mgds)
            _collect(*e, bindings, seen);

        cNames ret = cNames::getBuiltIns();
        for(const me* e: bindings)
            ret.add(e->_names);
        for(me* e: bindings)
            e->_resolve(ret);
        return ret;
    }

    nbool me::verify(const node& def, errReport& rpt) {
        WHEN(cLib::get(def)) .ret(true); // what a library declares is only for others.
        const cNames& names = resolveAll({&def});
        const cType* rep = get(def) TO(getRepresent());
        // whether an unknown name is wrong depends on the function which uses this. so it's not reported here.
        WHEN(!rep || !rep->getUnknown().empty()) .ret(true);
        const cMarshaler& marshaler = rep->getMarshaler(def, BOTH_WAYS) OR.ret(true); // it's not a struct.
        return marshaler.verify(*rep, def, names, rpt);
    }

    void me::_collect(const node& mgd, std::vector<me*>& to, std::vector<str>& seen) {
        str elem = elems::getType(mgd);
        if(elem) _collect(*elem, to, seen);
        const closure* aClosure = mgd.cast<closure>();
        if(aClosure) _collect(aClosure->getFunc(), to, seen);

        me* binding = get(mgd);
        nbool isFound = std::find(to.begin(), to.end(), binding) != to.end();
        if(binding && !isFound) to.push_back(binding);
        const baseFunc* func = mgd.cast<baseFunc>();
        // a function can take itself through other functions.
        for(const str& e: seen)
            if(e.get() == func) func = nullptr;
        if(func) {
            seen.push_back(str(*func));
            for(const param& p: func->getParams()) {
                str type = p.getOrigin().as<node>() OR_CONTINUE;
                _collect(*type, to, seen);
            }
            str ret = func->getRet() TO(template as<node>());
            if(ret) _collect(*ret, to, seen);
        }

        // it's the only case where fields matter to C.
        const obj* aStruct = binding && !isFound ? mgd.cast<obj>() : nullptr;
        if(aStruct)
            aStruct->getOwns().each([&](const std::string&, const node& own) {
                _collect(own, to, seen);
                return true;
            });
    }

    void me::_resolve(const cNames& names) {
        const cType& rep = _findRepresent() OR.ret();
        tstr<cType> new1 = rep.resolve(names);
        if(new1->getUnknown().empty()) _rep = new1; // it'll be reported by who uses the name.
    }

    const cType* me::getRepresent() const { return _rep.get(); }

    const cType* me::_findRepresent() const {
        const cType* ret = _decls.empty() ? nullptr : _decls[0].type.get();
        for(const cDecl& e: _decls) {
            const cStructType* cast = e.type->cast<cStructType>();
            if(!cast || !cast->isComplete()) continue;
            WHEN(e.name == _name || cast->getTag() == _name) .ret(cast);
            ret = cast; // others are usually written before the one that uses them.
        }
        return ret;
    }

    me::verification me::getVerification() const { return _verification; }

    void me::setVerification(verification new1) { _verification = new1; }

    const baseObj& me::getOrigin() const {
        static me inner;
        return inner;
    }
} // namespace by
