#include "core/worker/annotation/cAnnotation.hpp"
#include "core/ast/func.hpp"
#include "core/ast/obj.hpp"
#include "core/bridge/c/bind/cBinding.hpp"
#include "core/bridge/c/bind/cFunc.hpp"
#include "core/bridge/c/parse/cParser.hpp"
#include "core/bridge/c/type/cPtrType.hpp"
#include "core/builtin/scalar/nStr.hpp"

namespace by {

    BY(DEF_ME(cAnnotation))

    const std::string& me::getName() const {
        static std::string inner = "c";
        return inner;
    }

    node* me::annotate(node& def, errReport& rpt) const {
        const cDecls& decls = _parse(rpt);
        WHEN(decls.empty()) .ret(nullptr); // it's reported already.

        WHEN(def.isSub<cFunc>()) .exErr(getSrc().getPos(), ANNOTATION_TWICE, rpt, getName()).ret(nullptr);
        func* f = def.cast<func>();
        WHEN(f) .ret(_annotateFunc(*f, decls, rpt));

        const point& pos = getSrc().getPos();
        obj& cast = def.cast<obj>() OR.exErr(pos, C_WRONG_TARGET, rpt).ret(nullptr);
        for(const cDecl& e: decls)
            WHEN(!e.isTypedef && !e.name.empty()) .exErr(pos, C_NOT_TYPE, rpt, e.name).ret(nullptr);
        cBinding::attach(cast, decls);
        return &def;
    }

    cDecls me::_parse(errReport& rpt) const {
        const point& pos = getSrc().getPos();
        std::string src;
        for(const node& e: getArgs()) {
            const nStr& cast = e.cast<nStr>() OR.exErr(pos, ANNOTATION_NEEDS_STR, rpt, getName()).ret(cDecls());
            src += cast.get() + "\n"; // a long declaration can be split into some strings.
        }

        cParser parser(src);
        cDecls ret = parser.parse();
        WHEN(ret.empty()) .exErr(pos, C_SYNTAX_ERR, rpt, parser.getErr()).ret(ret);
        return ret;
    }

    node* me::_annotateFunc(func& def, const cDecls& decls, errReport& rpt) const {
        const point& pos = getSrc().getPos();
        const std::string& name = def.getSrc().getName();
        WHEN(!def.isAbstract()) .exErr(pos, C_FUNC_HAS_BODY, rpt, name).ret(nullptr);
        WHEN(decls.size() != 1) .exErr(pos, C_NOT_FUNC, rpt, name).ret(nullptr);

        const cDecl& decl = decls[0];
        const cFuncType* type = decl.type->cast<cFuncType>();
        WHEN(type && !decl.isTypedef) .ret(new cFunc(def, decl.name, *type));

        // a pointer to a function makes `def` a type of callback.
        const cPtrType* ptr = decl.type->cast<cPtrType>();
        WHEN(!decl.isTypedef || !ptr || !ptr->getPointee().isSub<cFuncType>())
            .exErr(pos, C_NOT_FUNC, rpt, name).ret(nullptr);
        cBinding::attach(def, decls);
        return &def;
    }
} // namespace by
