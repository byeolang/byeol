#include "core/worker/annotation/clibAnnotation.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/bind/cLib.hpp"
#include "core/builtin/scalar/nStr.hpp"
#include <filesystem>

namespace by {

    BY(DEF_ME(clibAnnotation))

    const std::string& me::getName() const {
        static std::string inner = "clib";
        return inner;
    }

    node* me::annotate(node& def, errReport& rpt) const {
        const point& pos = getSrc().getPos();
        obj& cast = def.cast<obj>() OR.exErr(pos, CLIB_ONLY_FOR_DEF, rpt).ret(nullptr);

        std::vector<std::string> names;
        for(const node& e: getArgs()) {
            const nStr* name = e.cast<nStr>();
            WHEN(!name || name->get().empty()) .exErr(pos, ANNOTATION_NEEDS_STR, rpt, getName()).ret(nullptr);
            names.push_back(name->get());
        }
        WHEN(names.empty()) .exErr(pos, ANNOTATION_NEEDS_STR, rpt, getName()).ret(nullptr);

        const std::string& file = getSrc().getFile() TO(getFileName()) OR.ret(nullptr);
        cLib* lib = new cLib(names, std::filesystem::path(file).parent_path().string(), pos);
        WHEN(!lib->attachTo(cast)) .exErr(pos, ANNOTATION_TWICE, rpt, getName()).ret(nullptr);
        return &def;
    }
} // namespace by
