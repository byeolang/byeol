#include "core/bridge/c/bind/cMemory.hpp"
#include "core/ast/obj.hpp"

namespace by {

    BY(DEF_ME(cMemory))

    namespace {
        const std::string NAME = "@mem";
    }

    const std::string& me::wType::getName() const { return NAME; }

    me* me::get(const obj& it) { return ((obj&) it).getOwns().get(NAME) TO(template cast<me>()); }

    me& me::of(obj& it) {
        me* found = get(it);
        WHEN(found) .ret(*found);

        me* ret = new me();
        it.getOwns().add(NAME, *ret);
        return *ret;
    }

    void me::split(obj& it) {
        const me& shared = get(it) OR.ret();
        it.getOwns().iterate(NAME).setVal(*new me(shared));
    }

    void* me::getAddr() const { return _isBound ? _addr : _bytes.empty() ? nullptr : (void*) _bytes.data(); }

    nbool me::isOwned() const { return !_isBound; }

    nbool me::isNul() const { return _isBound && !_addr; }

    void me::bind(void* addr) {
        _addr = addr;
        _isBound = true;
        _bytes.clear();
        _snapshot.clear();
    }

    void me::alloc(size_t size) {
        if(!_isBound && _bytes.empty()) _bytes.resize(size);
    }

    std::vector<nuchar>& me::getSnapshot() { return _snapshot; }

    const baseObj& me::getOrigin() const {
        static me inner;
        return inner;
    }
} // namespace by
