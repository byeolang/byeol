#include "core/bridge/c/bind/cCallback.hpp"
#include "core/ast/args.hpp"
#include "core/ast/closure.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/marshal/cMarshaler.hpp"
#include "core/builtin/scalar/nVoid.hpp"
#include "core/frame/thread.hpp"
#include <cstring>

namespace by {

    BY(DEF_ME(cCallback))

    me* me::of(const closure& func, const cFuncType& type) {
        typedef std::tuple<const baseObj*, const baseFunc*, std::string> key;
        static std::map<key, me*>* inner = new std::map<key, me*>(); // C can call it even while the process ends.

        me*& ret = (*inner)[key(&func.getOrigin(), &func.getFunc(), type.toStr())];
        WHEN(ret) .ret(ret);

        cSignature sign;
        errReport& ex = thread::get().getEx();
        WHEN(!sign.link(type, func.getFunc(), func.getSrc().getName(), FROM_C, cNames::getBuiltIns(), ex))
            .ret(nullptr);

        me* new1 = new me(func, sign);
        if(!new1->getAddr()) {
            delete new1;
            new1 = nullptr;
            BY_WHEN.exErr(C_NOT_SUPPORTED);
        }
        ret = new1;
        return ret;
    }

    void me::reportWrongThread() {
        if(_isWrongThread.exchange(false)) BY_WHEN.exErr(C_CALLED_ON_WRONG_THREAD);
    }

    me::cCallback(const closure& func, const cSignature& sign):
        _func(func),
        _sign(sign),
        _thread(std::this_thread::get_id()),
        _native(sign.getNative(), [this](void* ret, void** args) { _onCall(ret, args); }) {}

    me::~cCallback() = default;

    void* me::getAddr() const { return _native.getAddr(); }

    void me::_onCall(void* ret, void** args) {
        // nothing here can be thrown or reported to C. so C gets 0 on failure, and byeol gets the exception when the
        // function of C returns.
        if(std::this_thread::get_id() != _thread) _isWrongThread = true;
        else if(!_run(ret, args)) memset(ret, 0, _sign.getRet().type->getNative().getSize());
    }

    nbool me::_run(void* ret, void** args) {
        // C may keep calling after a failure, like `qsort()`. then the 1st exception is what matters.
        errReport& ex = thread::get().getEx();
        WHEN(cCall::hasFailed()) .ret(false);
        // C can call it even after main() ended, like `atexit()`. nothing of byeol can run then.
        WHEN(!thread::get().getNowFrame()) .ret(false);
        nidx exN = ex.len() - 1;

        cCall call;
        by::args mgds;
        for(const auto& e: _sign.getParams()) {
            str val = e.marshaler->toMgd(*e.type, *e.mgd, *args++, call) OR.ret(cCall::fail());
            mgds.add(*val);
        }

        const auto& to = _sign.getRet();
        str res = _func->eval(mgds);
        if(!res && to.mgd->isSub<nVoid>()) res = nVoid::singleton(); // an empty block returns nothing.
        WHEN(ex.inErr(NOT_SPECIFIED, exN) || !res || !call.runAfters()) .ret(cCall::fail());

        str casted = res->asImpli(*to.mgd) OR.ret(cCall::fail());
        auto returning = std::make_unique<cCall>();
        WHEN(!to.marshaler->toNative(*to.type, *casted, ret, *returning)) .ret(cCall::fail());
        _returned = casted;
        _returning = std::move(returning);
        return true;
    }
} // namespace by
