/// @file
#pragma once

#include "core/bridge/c/marshal/tnumberMarshaler.hpp"
#include "core/bridge/c/type/cCharType.hpp"

namespace by {

    /** @ingroup core
     *  @brief a number of C, including `bool`
     *  @tparam T the type of C itself. so its size follows the platform.
     */
    template <typename T> class tcScalarType: public cType {
        BY(CLASS(tcScalarType, cType))

    public:
        tcScalarType(const std::string& name): _name(name) {}

    public:
        std::string toStr() const override { return _name; }

        nativeType getNative() const override {
            WHEN((std::is_same<T, bool>::value)) .ret(nativeType::BOOL8);
            WHEN(std::is_floating_point<T>::value) .ret(sizeof(T) == 4 ? nativeType::FLT32 : nativeType::FLT64);
            return nativeType::makeInt(sizeof(T), std::is_signed<T>::value);
        }

        /** @brief names can differ, like `int` and `int32_t`. */
        nbool isSame(const cType& rhs) const override {
            return !rhs.isSub<cCharType>() && getNative().getKind() == rhs.getNative().getKind();
        }

        nbool isBytes() const override {
            return (sizeof(T) == 1 && !std::is_same<T, bool>::value) || std::is_same<T, wchar_t>::value;
        }

    protected:
        const cMarshalers& _getMarshalers() const override { return getNumberMarshalers<T>(); }

    private:
        std::string _name;
    };

    // MSVC can't make their meta types unless the classes were instantiated first.
    static_assert(sizeof(tcScalarType<nuchar>) + sizeof(tcScalarType<wchar_t>) > 0);
} // namespace by
