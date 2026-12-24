/// @file
#pragma once

#include "core/ast/baseFunc.hpp"
#include "core/ast/obj.hpp"
#include "core/type/funcType.hpp"
#include <functional>

namespace by {

    /** @ingroup core
     *  @brief a function which byeol adds to a type bound to C, like `isNul()`
     */
    class _nout cHelper: public baseFunc {
        BY(ME(cHelper, baseFunc), CLONE(cHelper))

    public:
        typedef std::function<str(obj&, const args&)> body;

    public:
        cHelper(const std::string& name, const params& ps, const node& ret, const body& onEval);

    public:
        const ntype& getType() const override;
        const baseObj& getOrigin() const override;

        using super::eval;
        str eval(const args& a) override;

        /** @brief adds helpers to @p def. a name which is already used is skipped. */
        static void addForHandle(obj& def);
        static void addForStruct(obj& def);

    private:
        static void _add(obj& def, me& new1);

    private:
        funcType _type;
        body _onEval;
    };
} // namespace by
