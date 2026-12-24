/// @file
#pragma once

#include "core/bridge/cpp/tbridger.hpp"
#include "core/builtin/ctype/tcNumberAsStr.hpp"
#include "core/builtin/ctype/tnumberAs.hpp"
#include "core/builtin/scalar/tscalar.hpp"
#include "core/type/as/impliAses.hpp"

namespace by {

    /** @ingroup core
     *  @brief base of the numbers which C has and byeol doesn't
     *  @details an operation which the type doesn't have is an error.
     *  @tparam T type of C++ to hold
     *  @tparam Me the derived class
     */
    template <typename T, typename Me> class tcNumber: public tscalar<T> {
        typedef tscalar<T> __superNumber;
        BY(ADT(tcNumber, __superNumber))

    public:
        tcNumber() = default;

        tcNumber(T val): super(val) {}

    public:
        using super::get;

        tstr<scalar> bitwiseNot() const override { return _onWrongOp("~"); }

        const baseObj& getOrigin() const override {
            static tbaseObjOrigin<Me> org(tbridger<Me>::ctor().template ctor<Me>().subs());
            const baseObj& supers = super::getOrigin();
            return &supers == this ? org : supers;
        }

    protected:
        tstr<scalar> _add(const scalar& rhs, nbool reversed) const override {
            return _calc(rhs, reversed, [](wrap l, wrap r) { return l + r; });
        }

        tstr<scalar> _sub(const scalar& rhs, nbool reversed) const override {
            return _calc(rhs, reversed, [](wrap l, wrap r) { return l - r; });
        }

        tstr<scalar> _mul(const scalar& rhs, nbool reversed) const override {
            return _calc(rhs, reversed, [](wrap l, wrap r) { return l * r; });
        }

        tstr<scalar> _bitwiseAnd(const scalar&, nbool) const override { return _onWrongOp("&"); }

        tstr<scalar> _bitwiseXor(const scalar&, nbool) const override { return _onWrongOp("^"); }

        tstr<scalar> _bitwiseOr(const scalar&, nbool) const override { return _onWrongOp("|"); }

        tstr<scalar> _lshift(const scalar&, nbool) const override { return _onWrongOp("<<"); }

        tstr<scalar> _rshift(const scalar&, nbool) const override { return _onWrongOp(">>"); }

        nbool _eq(const scalar& rhs) const override { return get() == _to(rhs); }

        nbool _ne(const scalar& rhs) const override { return get() != _to(rhs); }

        nbool _gt(const scalar& rhs) const override { return get() > _to(rhs); }

        nbool _lt(const scalar& rhs) const override { return get() < _to(rhs); }

        nbool _ge(const scalar& rhs) const override { return get() >= _to(rhs); }

        nbool _le(const scalar& rhs) const override { return get() <= _to(rhs); }

        nbool _logicalAnd(const scalar& rhs) const override { return get() && _to(rhs); }

        nbool _logicalOr(const scalar& rhs) const override { return get() || _to(rhs); }

        scalar& _mov(const scalar& rhs) override {
            get() = _to(rhs);
            return *this;
        }

    protected:
        // overflow of a signed integer is undefined in C++. it isn't for an unsigned one.
        typedef typename std::conditional<std::is_integral<T>::value, uint64_t, T>::type wrap;

        // it's 0 if the conversion failed. the error is already recorded then.
        T _to(const scalar& rhs) const {
            tstr<Me> casted = rhs.as<Me>();
            return casted ? casted->get() : T();
        }

        template <typename F> tstr<scalar> _calc(const scalar& rhs, nbool reversed, F&& func) const {
            T other = _to(rhs);
            return new Me((T) (reversed ? func(other, get()) : func(get(), other)));
        }

        tstr<scalar> _onWrongOp(const nchar* op) const {
            return BY_WHEN.exErr(WRONG_OP, op, this->getType()).ret(tstr<scalar>());
        }
    };
} // namespace by
