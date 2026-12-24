/// @file
#pragma once

#include "core/bridge/c/cType.hpp"
#include <memory>
#include <set>

namespace by {

    /** @ingroup core
     *  @brief names of the types of C and what they mean
     */
    class _nout cNames {
        BY(ME(cNames))

    public:
        /** @return what C itself and `stdint.h`, `stddef.h` and `stdbool.h` define, and `time_t`, `clock_t` and
         * `ssize_t`. */
        static const me& getBuiltIns();

    public:
        /** @return nullptr if there is no such name here. */
        const cType* get(const std::string& name) const;
        /** @return one which doesn't know @p name. it stops a name from being replaced with itself forever. */
        me without(const std::string& name) const;
        /** @return one for the fields of the struct @p name. it can't have itself, but can have a pointer to itself. */
        me ofFields(const std::string& name) const;
        /** @return one for what a pointer refers to. it knows every name again only if a struct has the pointer.
         *          `typedef foo* foo` never ends otherwise. */
        me ofPointee() const;
        void add(const std::string& name, const cType& type);
        /** @brief adds typedefs and tags of structs. */
        void add(const cDecls& decls);
        void add(const me& rhs);

    private:
        typedef std::map<std::string, tstr<cType>> types;

        std::shared_ptr<const types> _types = std::make_shared<types>(); // copies share it until one of them changes.
        std::set<std::string> _hiddens;
        nbool _isInStruct = false;
    };
} // namespace by
