#include "core/bridge/c/bind/cSignature.hpp"
#include "core/ast/baseFunc.hpp"
#include "core/ast/params.hpp"
#include "core/bridge/c/bind/cBinding.hpp"
#include "core/bridge/c/marshal/cMarshaler.hpp"
#include "core/bridge/c/marshal/elems.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/builtin/ctype.hpp"
#include "core/builtin/scalar.hpp"

namespace by {

    BY(DEF_ME(cSignature))

    namespace {
        /** @return the type of C that suits an argument of `...`, where C doesn't tell its type. */
        tstr<cType> _findVariadic(const node& mgd) {
            static const cNames& names = cNames::getBuiltIns();
            static const std::pair<const ntype*, tstr<cType>> pairs[] = {
                {&ttype<nInt>::get(), *names.get("int")},
                {&ttype<cInt64>::get(), *names.get("long long")},
                {&ttype<cUint64>::get(), *names.get("unsigned long long")},
                {&ttype<cFloat64>::get(), *names.get("double")},
                {&ttype<nStr>::get(), new cPtrType(*names.get("char"), true)},
                {&ttype<cPtr>::get(), new cPtrType(*names.get("void"), false)},
            };
            for(const auto& e: pairs)
                WHEN(mgd.getType() == *e.first) .ret(e.second);

            // it's passed by its address if it stands for something of C.
            const cType& rep = cBinding::get(mgd) TO(getRepresent()) OR.ret(tstr<cType>());
            return rep.isSub<cPtrType>() ? tstr<cType>(rep) : tstr<cType>(new cPtrType(rep, false));
        }

        std::string _getName(const node& mgd) {
            str elem = elems::getType(mgd);
            return elem ? _getName(*elem) + "[]" : mgd.getType().getName();
        }
    } // namespace

    me::cSignature(): _ret{tstr<cType>(), nullptr, str()}, _native(nativeType::NONE, {}) {}

    nbool me::link(const cFuncType& type, const baseFunc& mgd, const std::string& name, cFlow flow, const cNames& names,
        errReport& rpt) {
        const params& ps = mgd.getParams();
        const cDecls& cs = type.getParams();
        ncnt len = (ncnt) cs.size();
        nbool isLenFit = type.isVariadic() ? ps.len() >= len : ps.len() == len;
        WHEN(!isLenFit) .exErr(mgd, C_PARAM_LEN_NOT_MATCH, rpt, name, len, ps.len()).ret(false);

        // checks everything to report all mistakes at once.
        nbool isOk = true;
        std::vector<nativeType> natives;
        _params.clear();
        for(nidx n = 0; n < ps.len(); n++) {
            str org = ps[n].getOrigin().as<node>();
            tstr<cType> c = n < len ? cs[n].type : org ? _findVariadic(*org) : tstr<cType>();
            if(!org) BY_WHEN.exErr(mgd, TYPE_NOT_EXIST, rpt, ps[n].getName());
            else if(!c) BY_WHEN.exErr(mgd, C_WRONG_VARIADIC, rpt, ps[n].getName(), _getName(*org));
            isOk = isOk && org && c;
            if(!org || !c) continue;

            conversion new1{c, nullptr, org};
            _match(new1, flow, ps[n].getName(), mgd, names, rpt);
            isOk = isOk && new1.marshaler;
            natives.push_back(c->getNative());
            _params.push_back(new1);
        }

        str ret = mgd.getRet() TO(template as<node>()) OR.exErr(mgd, NO_RET_TYPE, rpt).ret(false);
        _ret = {tstr<cType>(type.getRet()), nullptr, ret};
        _match(_ret, flow == TO_C ? FROM_C : TO_C, "", mgd, names, rpt);
        WHEN(!isOk || !_ret.marshaler) .ret(false);

        nativeType nativeRet = type.getRet().getNative();
        _native = type.isVariadic() ? nativeCall(nativeRet, natives, len) : nativeCall(nativeRet, natives);
        WHEN(!_native.isValid()) .exErr(mgd, C_NOT_SUPPORTED, rpt).ret(false);
        return true;
    }

    void me::_match(conversion& to, cFlow flow, const std::string& param, const node& src, const cNames& names,
        errReport& rpt) const {
        const cMarshaler* found = to.type->getMarshaler(*to.mgd, flow);
        const std::string& mgd = _getName(*to.mgd);
        if(found) {
            if(found->verify(*to.type, *to.mgd, names, rpt)) to.marshaler = found;
        } else if(param.empty())
            BY_WHEN.exErr(src, C_RET_NOT_MATCH, rpt, mgd, to.type->toStr(), to.type->getHint(flow));
        else BY_WHEN.exErr(src, C_PARAM_NOT_MATCH, rpt, param, mgd, to.type->toStr(), to.type->getHint(flow));
    }

    const std::vector<me::conversion>& me::getParams() const { return _params; }

    const me::conversion& me::getRet() const { return _ret; }

    const nativeCall& me::getNative() const { return _native; }
} // namespace by
