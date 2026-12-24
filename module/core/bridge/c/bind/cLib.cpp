#include "core/bridge/c/bind/cLib.hpp"
#include "core/ast/node.inl"
#include "core/ast/obj.hpp"
#include <algorithm>
#include <filesystem>

namespace by {

    BY(DEF_ME(cLib))

    namespace {
        namespace fs = std::filesystem;
        const std::string NAME = "@clib";
    } // namespace

    const std::string& me::wType::getName() const { return NAME; }

    me::cLib(const std::vector<std::string>& names, const std::string& dir, const point& pos):
        _names(names), _dir(dir), _pos(pos) {}

    me* me::get(const node& def) { return ((node&) def).sub<me>(NAME); }

    nbool me::attachTo(obj& def) {
        WHEN(get(def)) .ret(false);
        return def.getShares().add(NAME, *this);
    }

    nbool me::load() {
        WHEN(_lib || !_err.empty()) .ret(_lib != nullptr);

        for(const std::string& path: _makePaths()) {
            // never unload it. threads or handlers which the library left can run after this is gone.
            _lib = new dlib(path);
            auto err = _lib->load();
            WHEN(_lib->isLoaded()) .ret(true);

            // the reason of a missing file is obvious, and macOS makes it too long.
            _err += "\n\t" + path + (fs::exists(path) && err.has() ? ": " + *err : "");
            delete _lib;
            _lib = nullptr;
        }
        return false;
    }

    nbool me::load(errReport& rpt) {
        WHEN(load()) .ret(true);
        // every function of this fails for the same reason. once is enough.
        if(!_isReported) BY_WHEN.exErr(_pos, C_LIB_NOT_FOUND, rpt, getName(), _err);
        _isReported = true;
        return false;
    }

    std::string me::getName() const {
        std::string ret;
        for(const std::string& e: _names)
            ret += (ret.empty() ? "" : ", ") + e;
        return ret;
    }

    void* me::find(const std::string& func) {
        WHEN(!load()) .ret(nullptr);
        auto ret = _lib->accessFunc<void*>(func);
        return ret.has() ? *ret : nullptr;
    }

    std::vector<std::string> me::_makePaths() const {
        std::vector<std::string> ret;
        auto add = [&ret](const std::string& path) {
            if(std::find(ret.begin(), ret.end(), path) == ret.end()) ret.push_back(path);
        };
        for(const std::string& name: _names) {
            if(fs::path(name).has_parent_path()) {
                add((fs::path(_dir) / name).string()); // an absolute one stays as it is.
                continue;
            }

            // a library shipped with the source comes before the one of the system.
            for(const std::string& file: dlib::makePaths(name))
                if(!fs::path(file).has_parent_path()) add((fs::path(_dir) / file).string());
            for(const std::string& file: dlib::makePaths(name))
                add(file);
        }
        return ret;
    }

    const baseObj& me::getOrigin() const {
        static me inner;
        return inner;
    }
} // namespace by
