#include "core/bridge/c/marshal/structMarshaler.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/bind/cBinding.hpp"
#include "core/bridge/c/bind/cMemory.hpp"
#include "core/bridge/c/cCall.hpp"
#include "core/bridge/c/type/cStructType.hpp"
#include <algorithm>
#include <cstring>
#include <set>

namespace by {

    BY(DEF_ME(structMarshaler))

    namespace {
        const cDecls& _getFields(const cType& type) { return ((const cStructType&) type).getFields(); }

        /** @param func gets a field, and where it is and how long it is in bytes. it stops the loop by returning false.
         *  @return false if it was stopped. */
        template <typename F> nbool _eachField(const cType& type, F&& func) {
            const nativeType& native = type.getNative();
            const cDecls& fields = _getFields(type);
            for(size_t n = 0; n < fields.size(); n++)
                WHEN(!func(fields[n], native.getOffsets()[n], fields[n].type->getNative().getSize())) .ret(false);
            return true;
        }
    } // namespace

    nbool me::isMatch(const cType& type, const node& mgd, cFlow) const {
        const cType& rep = cBinding::get(mgd) TO(getRepresent()) OR.ret(false);
        return mgd.isSub<obj>() && _getFields(type).size() > 0 && type.isSame(rep);
    }

    nbool me::verify(const cType& type, const node& mgd, const cNames& names, errReport& rpt) const {
        cBinding& binding = cBinding::get(mgd) OR.ret(false);
        WHEN(binding.getVerification() != cBinding::NOT_VERIFIED) .ret(binding.getVerification() == cBinding::OK);

        const obj& def = mgd.cast<obj>() OR.ret(false);
        const std::string& name = def.getType().getName();
        // fields can refer to this struct again, like a callback which takes it.
        binding.setVerification(cBinding::OK);
        nbool isOk = true;
        std::set<std::string> fields;
        for(const cDecl& e: _getFields(type)) {
            fields.insert(e.name);
            const node* own = def.getOwns().get(e.name);
            const cMarshaler* marshaler = own ? e.type->getMarshaler(*own, BOTH_WAYS) : nullptr;
            if(!own)
                BY_WHEN.exErr(def, C_FIELD_NOT_EXIST, rpt, name, e.name, e.type->toStr(), e.type->getHint(BOTH_WAYS));
            else if(!marshaler)
                BY_WHEN.exErr(def, C_FIELD_NOT_MATCH, rpt, name, e.name, own->getType().getName(), e.type->toStr(),
                    e.type->getHint(BOTH_WAYS));
            isOk = marshaler && marshaler->verify(*e.type, *own, names, rpt) && isOk;
        }

        def.getOwns().each([&](const std::string& key, const node&) {
            nbool isExtra = key[0] != '@' && !fields.count(key);
            if(isExtra) BY_WHEN.exErr(def, C_FIELD_EXTRA, rpt, name, key, type.toStr());
            isOk = isOk && !isExtra;
            return true;
        });
        binding.setVerification(isOk ? cBinding::OK : cBinding::WRONG);
        return isOk;
    }

    nbool me::toNative(const cType& type, node& val, void* to, cCall& call) const {
        obj& cast = val.cast<obj>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
        return _write(type, cast, to, call);
    }

    str me::toMgd(const cType& type, const node& mgd, const void* from, cCall& call) const {
        str ret = make(mgd) OR.ret(str());
        return update(type, *ret, from, call);
    }

    str me::update(const cType& type, node& old, const void* from, cCall& call) const {
        obj& cast = old.cast<obj>() OR.ret(str());
        nbool isOk = _eachField(type, [&](const cDecl& field, ncnt at, ncnt) {
            return _readField(field, cast, (const nuchar*) from + at, call);
        });
        return isOk ? str(old) : str();
    }

    nbool me::push(const cType& type, obj& it, cCall& call) {
        cMemory& mem = cMemory::of(it);
        WHEN(mem.isNul()) .ret(true); // there is nowhere to write.

        size_t size = (size_t) type.getNative().getSize();
        mem.alloc(size);
        nuchar* addr = (nuchar*) mem.getAddr();
        nuchar* now = (nuchar*) call.alloc(size);
        WHEN(!_write(type, it, now, call)) .ret(false);

        std::vector<nuchar>& last = mem.getSnapshot();
        last.resize(size);
        type.eachPart(0, [&](ncnt at, ncnt len) {
            if(memcmp(now + at, last.data() + at, len) != 0) memcpy(addr + at, now + at, len);
        });
        last.assign(now, now + size);
        return true;
    }

    nbool me::pull(const cType& type, obj& it, cCall& call, nbool isForced) {
        const cMemory* found = cMemory::get(it);
        WHEN(!found || !found->getAddr()) .ret(true); // C hasn't seen it yet.

        cMemory& mem = cMemory::of(it);
        size_t size = (size_t) type.getNative().getSize();
        const nuchar* addr = (const nuchar*) mem.getAddr();
        std::vector<nuchar>& last = mem.getSnapshot();
        nbool isAll = isForced || last.empty();
        last.resize(size);

        // parts which C didn't change keep what byeol has now. it's still to be written.
        std::vector<nuchar> merged(size);
        WHEN(!isAll && !_write(type, it, merged.data(), call)) .ret(false);
        std::vector<std::pair<ncnt, ncnt>> changes;
        type.eachPart(0, [&](ncnt at, ncnt len) {
            WHEN(!isAll && memcmp(addr + at, last.data() + at, len) == 0) .ret();
            memcpy(merged.data() + at, addr + at, len);
            changes.push_back({at, len});
        });
        auto isIn = [&](ncnt at, ncnt len) {
            return std::any_of(changes.begin(), changes.end(),
                [&](const auto& e) { return e.first >= at && e.first < at + len; });
        };
        nbool isOk = _eachField(type, [&](const cDecl& field, ncnt at, ncnt len) {
            return !isIn(at, len) || _readField(field, it, merged.data() + at, call);
        });
        WHEN(!isOk) .ret(false);

        // not a copy of the memory of C: bytes after the end of a string aren't what byeol would write.
        std::vector<nuchar> now(size);
        WHEN(!_write(type, it, now.data(), call)) .ret(false);
        for(const auto& e: changes)
            memcpy(last.data() + e.first, now.data() + e.first, e.second);
        return true;
    }

    str me::make(const node& mgd) {
        const obj& cast = mgd.cast<obj>() OR.ret(str());
        str ret = (node*) cast.getOrigin().clone();
        ret->eval(baseObj::COMMON_NAME); // fields get their default values.
        return ret;
    }

    nbool me::_write(const cType& type, obj& from, void* to, cCall& call) {
        return _eachField(type, [&](const cDecl& field, ncnt at, ncnt) {
            node& own = from.getOwns().get(field.name) OR.ret(false);
            const cMarshaler& marshaler =
                field.type->getMarshaler(own, BOTH_WAYS) OR.exErr(C_WRONG_VALUE, own, field.type->toStr()).ret(false);
            return marshaler.toNative(*field.type, own, (nuchar*) to + at, call);
        });
    }

    nbool me::_readField(const cDecl& field, obj& to, const void* from, cCall& call) {
        auto own = to.getOwns().iterate(field.name);
        WHEN(!own) .ret(false);
        node& old = own.getVal() OR.ret(false);
        const cMarshaler& marshaler = field.type->getMarshaler(old, BOTH_WAYS) OR.ret(false);
        str new1 = marshaler.update(*field.type, old, from, call) OR.ret(false);
        if(new1.get() != &old) own.setVal(*new1);
        return true;
    }
} // namespace by
