/// @file
#pragma once

#include "core/builtin/ctype/tcNumber.hpp"

namespace by {

    /** @ingroup core
     *  @brief base of the integers which C has and byeol doesn't
     *  @details unlike `int`, a wrong operation is an error instead of a silent one: dividing by 0, shifting out of the
     *  bits. overflow wraps around as `int` does.
     *  @tparam T type of C++ to hold
     *  @tparam Me the derived class
     */
    template <typename T, typename Me> class tcInt: public tcNumber<T, Me> {
        typedef tcNumber<T, Me> __superInt;
        BY(ADT(tcInt, __superInt))
        typedef typename super::wrap wrap;

    public:
        tcInt() = default;

        tcInt(T val): super(val) {}

    public:
        using super::get;

        tstr<scalar> bitwiseNot() const override { return new Me(~get()); }

        std::string asStr() const { return std::to_string(get()); }

    protected:
        tstr<scalar> _div(const scalar& rhs, nbool reversed) const override {
            return _divide(rhs, reversed, [](T l, T r) { return l / r; }, false);
        }

        tstr<scalar> _mod(const scalar& rhs, nbool reversed) const override {
            return _divide(rhs, reversed, [](T l, T r) { return l % r; }, true);
        }

        tstr<scalar> _bitwiseAnd(const scalar& rhs, nbool reversed) const override {
            return this->_calc(rhs, reversed, [](wrap l, wrap r) { return l & r; });
        }

        tstr<scalar> _bitwiseXor(const scalar& rhs, nbool reversed) const override {
            return this->_calc(rhs, reversed, [](wrap l, wrap r) { return l ^ r; });
        }

        tstr<scalar> _bitwiseOr(const scalar& rhs, nbool reversed) const override {
            return this->_calc(rhs, reversed, [](wrap l, wrap r) { return l | r; });
        }

        tstr<scalar> _lshift(const scalar& rhs, nbool reversed) const override {
            return _shift(rhs, reversed, "<<", [](T l, T r) { return (T) ((wrap) l << r); });
        }

        tstr<scalar> _rshift(const scalar& rhs, nbool reversed) const override {
            return _shift(rhs, reversed, ">>", [](T l, T r) { return l >> r; });
        }

    private:
        template <typename F> tstr<scalar> _divide(const scalar& rhs, nbool reversed, F&& func, nbool isMod) const {
            T other = this->_to(rhs);
            T l = reversed ? other : get(), r = reversed ? get() : other;
            WHEN(r == T()) .exErr(DIVIDED_BY_ZERO, std::to_string(l)).ret(tstr<scalar>());
            // the cpu traps on dividing the minimum value by -1.
            nbool isMinus1 = std::is_signed<T>::value && r == (T) -1;
            WHEN(isMinus1) .ret(tstr<scalar>(new Me(isMod ? 0 : (T) ((wrap) 0 - (wrap) l))));
            return new Me(func(l, r));
        }

        template <typename F> tstr<scalar> _shift(const scalar& rhs, nbool reversed, const nchar* op, F&& func) const {
            T other = this->_to(rhs);
            T l = reversed ? other : get(), r = reversed ? get() : other;
            WHEN(r < T() || r >= (T) (sizeof(T) * 8)) .exErr(WRONG_SHIFT, op, std::to_string(r)).ret(tstr<scalar>());
            return new Me(func(l, r));
        }
    };
} // namespace by
