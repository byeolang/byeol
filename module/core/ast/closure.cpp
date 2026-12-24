#include "core/ast/closure.hpp"
#include "core/frame/thread.hpp"
#include "core/frame/frameInteract.hpp"
#include "core/worker/visitor/visitor.hpp"
#include "core/ast/exprs/getExpr.hpp"
#include "core/ast/exprs/defNestedFuncExpr.hpp"
#include "core/ast/baseFunc.hpp"
#include "core/type/typeMaker.hpp"

namespace by {
    BY(DEF_ME(closure), DEF_VISIT())

    namespace {
        funcType _makeClosureType(const baseFunc& from) {
            const ntype& t = from.getType();
            return typeMaker::make<closure>(t.getParams(), t.getRet());
        }
    }

    me::closure(const baseObj& org, const baseFunc& func): _org(org), _func(func), _type(_makeClosureType(func)) {}

    const ntype& me::getType() const { return _type; }

    scope& me::subs() { return _func->subs(); }

    priorType me::prioritize(const args& a) const { return _func->prioritize(a); }

    const modifier& me::getModifier() const { return _func->getModifier(); }

    str me::eval(const args& a) {
        BY_I("running closure for %s.%s", *_org, *_func);
        WHEN(!_func) .ret(str());

        tmay<args> evaled = a.evalAll(_func->getParams()) OR.ret(str());
        evaled->setMe(*_org);
        return _func->eval(*evaled);
    }

    const baseObj& me::getOrigin() const { return *_org; }

    const baseFunc& me::getFunc() const { return *_func; }

    params& me::getParams() {
        static dumParams dummy;
        WHEN_NUL(_func).ret(dummy);
        return _func->getParams();
    }

    const node* me::getRet() const { return _func TO(getRet()); }

    const src& me::getSrc() const { return _func ? _func->getSrc() : dumSrc::singleton(); }

    me* me::make(const node& e) {
        WHEN(baseFunc::isFuncButNotClosure(e)) .ret(_make((baseFunc&) e));
        WHEN(e.isSub<getExpr>()) .ret(_make((getExpr&) e));
        WHEN(e.isSub<defNestedFuncExpr>()) .ret(_make((defNestedFuncExpr&) e));
        return nullptr;
    }

    me* me::_make(const baseFunc& e) {
        const baseObj& meObj = thread::get().getNowFrame() TO(getMe()) TO(template cast<baseObj>()) OR.ret(nullptr);

        BY_I("make a closure for %s.%s", meObj, e);
        return new me(meObj, e);
    }

    me* me::_make(const getExpr& e) {
        // TODO: refactor this to not use coreInternal.
        str mayMe = e.getMe() TO(infer());
        frame* fr = mayMe->cast<frame>();
        str found = coreInternal::onGet(e, *mayMe) OR.ret(nullptr);
        WHEN(!found->isSub<baseFunc>()) .ret(nullptr);
        // it's evaluated only after it turned out to be a func, because the caller evaluates it again otherwise.
        // the object can have another func than the one its type has.
        if(!fr) {
            mayMe = e.getMe() TO(template as<node>()) OR.ret(nullptr);
            found = coreInternal::onGet(e, *mayMe) OR.ret(nullptr);
        }
        baseFunc& cast = found->cast<baseFunc>() OR.ret(nullptr);
        tstr<baseObj> meObj =
            (fr ? fr->getMe() TO(template cast<baseObj>()) : mayMe TO(template cast<baseObj>())) OR.ret(nullptr);

        BY_I("make a closure for %s.%s", meObj, cast.getSrc().getName());
        return new me(*meObj, cast);
    }

    me* me::_make(defNestedFuncExpr& e) { return _make(e.eval()->cast<baseFunc>()); }
} // namespace by
