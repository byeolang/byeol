/// @file
#pragma once

#include "core/ast/baseObj.hpp"

namespace by {

    /** @ingroup core
     *  @brief a library of C which was attached to a definition of byeol by `:clib`
     *  @details it's kept as a hidden sub of the definition.
     */
    class _nout cLib: public baseObj {
        class _nout wType: public ntype {
        public:
            const std::string& getName() const override;
        };
        BY(CLASS(cLib, baseObj, wType))

    public:
        cLib() = default;
        /**
         * @param names candidates. the first one which can be loaded is used.
         * @param dir where the source file is. a name with a slash starts from here.
         * @param pos where `:clib` is.
         */
        cLib(const std::vector<std::string>& names, const std::string& dir, const point& pos);

    public:
        /** @return nullptr if nothing is attached to @p def. */
        static me* get(const node& def);
        /** @return false if one is attached already. */
        nbool attachTo(obj& def);

        /** @brief loads the library if it hasn't tried yet. */
        nbool load();
        /** @brief loads it, and tells @p rpt why it failed only once. */
        nbool load(errReport& rpt);
        /** @return names which `:clib` got. */
        std::string getName() const;
        /** @return nullptr if there is no such function. */
        void* find(const std::string& func);

        const baseObj& getOrigin() const override;

    private:
        std::vector<std::string> _makePaths() const;

    private:
        std::vector<std::string> _names;
        std::string _dir;
        point _pos;
        std::string _err;
        dlib* _lib = nullptr;
        nbool _isReported = false;
    };
} // namespace by
