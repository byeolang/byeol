#include "core/worker/annotation/annotation.hpp"
#include "core/ast/src/dumSrc.hpp"

namespace by {

    BY_DEF_ME(annotation)

    me* me::make(const std::string& name) {
        for(const type* sub: ttype<me>::get().getLeafs()) {
            me* new1 = sub->makeAs<me>();
            WHEN(new1 && new1->getName() == name) .ret(new1);
            delete new1;
        }
        return nullptr;
    }

    const args& me::getArgs() const {
        static args dummy;
        return _args ? *_args : dummy;
    }

    void me::setArgs(const args& new1) { _args.bind(new1); }

    const src& me::getSrc() const { return _src ? *_src : dumSrc::singleton(); }

    void me::setSrc(const src& new1) { _src.bind(new1); }
} // namespace by
