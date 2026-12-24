/// @file
#pragma once

#include "core/bridge/c/marshal/cMarshaler.hpp"
#include "core/builtin/ctype.hpp"
#include "core/builtin/ctype/tnumberAs.hpp"
#include "core/builtin/scalar.hpp"

namespace by {

    /** @ingroup core
     *  @brief a number of C, `T` ↔ a number of byeol, `Mgd`
     *  @details an argument can be of any width because its value is checked on each call. but what C gives can be any
     *  value of `T`, so `Mgd` has to hold all of them.
     */
    template <typename T, typename Mgd> class tnumberMarshaler: public cMarshaler {
        typedef typename Mgd::trait M;
        typedef std::numeric_limits<T> tLimits;
        typedef std::numeric_limits<M> mLimits;

        static constexpr nbool IS_FLOATING = std::is_floating_point<T>::value;
        static constexpr nbool IS_SAME_KIND = IS_FLOATING == std::is_floating_point<M>::value &&
            std::is_same<T, bool>::value == std::is_same<M, nbool>::value;
        // digits don't count the bit of sign.
        static constexpr nbool IS_WIDE =
            mLimits::digits >= tLimits::digits && (mLimits::is_signed || !tLimits::is_signed);

    public:
        nbool isMatch(const cType&, const node& mgd, cFlow flow) const override {
            return mgd.isSub<Mgd>() && IS_SAME_KIND && (IS_WIDE || flow == TO_C);
        }

        std::string getFit(const cType&, cFlow) const override {
            return IS_SAME_KIND && IS_WIDE ? ttype<Mgd>::get().getName() : "";
        }

        nbool toNative(const cType& type, node& val, void* to, cCall&) const override {
            const Mgd& cast = val.cast<Mgd>() OR.exErr(C_WRONG_VALUE, val, type.toStr()).ret(false);
            nbool isFit = tnumberCast<T, M>::isFit(cast.get());
            WHEN(!isFit) .exErr(NUM_OUT_OF_RANGE, val.as<nStr>()->get(), type.toStr()).ret(false);
            T casted = (T) cast.get();
            memcpy(to, &casted, sizeof(T));
            return true;
        }

        str toMgd(const cType&, const node&, const void* from, cCall&) const override {
            T val;
            memcpy(&val, from, sizeof(T));
            return new Mgd((M) val);
        }
    };

    /** @return every number of byeol, in the order to recommend. */
    template <typename T> const cMarshalers& getNumberMarshalers() {
        static tnumberMarshaler<T, nBool> aBool;
        static tnumberMarshaler<T, nByte> aByte;
        static tnumberMarshaler<T, nInt> aInt;
        static tnumberMarshaler<T, cInt64> aInt64;
        static tnumberMarshaler<T, cUint64> aUint64;
        static tnumberMarshaler<T, nFlt> aFlt;
        static tnumberMarshaler<T, cFloat64> aFloat64;
        static cMarshalers inner = {&aBool, &aByte, &aInt, &aInt64, &aUint64, &aFlt, &aFloat64};
        return inner;
    }
} // namespace by
