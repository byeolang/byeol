#include "core/bridge/c/type/cStructType.hpp"
#include "core/bridge/c/bind/cHelper.hpp"
#include "core/bridge/c/cNames.hpp"
#include "core/bridge/c/marshal/structMarshaler.hpp"
#include "core/bridge/c/type/cPtrType.hpp"

namespace by {

    BY(DEF_ME(cStructType))

    namespace {
        nativeType _makeNative(const cDecls& fields) {
            std::vector<nativeType> ret;
            for(const cDecl& e: fields)
                ret.push_back(e.type->getNative());
            return nativeType::makeStruct(ret);
        }
    } // namespace

    me::cStructType(const std::string& tag): _tag(tag), _isComplete(false), _native(nativeType::STRUCT) {}

    me::cStructType(const std::string& tag, const cDecls& fields, const std::string& alias):
        _tag(tag), _alias(alias), _fields(fields), _isComplete(true), _native(_makeNative(fields)) {}

    const std::string& me::getTag() const { return _tag; }

    nbool me::isComplete() const { return _isComplete; }

    const cDecls& me::getFields() const { return _fields; }

    std::string me::toStr() const {
        WHEN(!_tag.empty()) .ret("struct " + _tag);
        WHEN(!_alias.empty()) .ret(_alias);

        std::string ret = "struct { ";
        for(const cDecl& e: _fields)
            ret += e.type->toStr() + " " + e.name + "; ";
        return ret + "}";
    }

    nativeType me::getNative() const { return _native; }

    void me::eachPart(ncnt at, const std::function<void(ncnt at, ncnt len)>& func) const {
        for(size_t n = 0; n < _fields.size(); n++)
            _fields[n].type->eachPart(at + _native.getOffsets()[n], func);
    }

    tstr<cType> me::resolve(const cNames& names) const {
        if(!_isComplete) {
            const cType& found = names.get(toStr()) OR.ret(tstr<cType>(*this));
            return found.resolve(names.without(toStr()));
        }

        const cNames& others = names.ofFields(toStr());
        cDecls fields = _fields;
        for(cDecl& e: fields)
            e.type = e.type->resolve(others);
        return new me(_tag, fields, _alias);
    }

    std::string me::_findUnknown(std::set<std::string>& seen) const {
        WHEN(!seen.insert(toStr()).second) .ret("");
        for(const cDecl& e: _fields) {
            std::string ret = e.type->_findUnknown(seen);
            WHEN(!ret.empty()) .ret(ret);
        }
        return "";
    }

    tstr<cType> me::toHandle() const {
        WHEN(_isComplete) .ret(tstr<cType>());
        return new cPtrType(*this, false);
    }

    void me::addHelpers(obj& def) const {
        if(_isComplete) cHelper::addForStruct(def);
        else cHelper::addForHandle(def);
    }

    const cMarshalers& me::_getMarshalers() const {
        static structMarshaler aStruct;
        static cMarshalers inner = {&aStruct};
        return inner;
    }
} // namespace by
