#include "core/bridge/c/cCall.hpp"

namespace by {

    BY(DEF_ME(cCall))

    namespace {
        thread_local nbool _hasFailed = false;
    }

    void* me::alloc(size_t size) {
        size_t len = size / sizeof(std::max_align_t) + 1;
        _mems.emplace_back(new std::max_align_t[len]());
        return _mems.back().get();
    }

    void me::addAfter(const std::function<nbool()>& after) { _afters.push_back(after); }

    nbool me::runAfters() {
        nbool ret = true;
        for(const auto& after: _afters)
            ret = after() && ret;
        _afters.clear();
        return ret;
    }

    nbool me::run(const nativeCall& func, void* addr, void* ret, void** args) {
        // a callback can call C again.
        nbool prev = _hasFailed;
        _hasFailed = false;
        func.call(addr, ret, args);
        nbool isOk = !_hasFailed;
        _hasFailed = prev;
        return isOk;
    }

    nbool me::hasFailed() { return _hasFailed; }

    nbool me::fail() {
        _hasFailed = true;
        return false;
    }
} // namespace by
