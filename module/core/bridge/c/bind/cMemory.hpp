/// @file
#pragma once

#include "core/ast/baseObj.hpp"

namespace by {

    /** @ingroup core
     *  @brief the memory of C that an object of byeol stands for
     *  @details it's kept as a hidden sub of each object. there are 2 cases:
     *    - byeol owns it: it's a struct which byeol made. the address doesn't change while the object lives.
     *    - C owns it: C gave its address. byeol can't know when it's released.
     *
     *  a copied object has the same address if C owns it. otherwise it has its own copy.
     */
    class _nout cMemory: public baseObj {
        class _nout wType: public ntype {
        public:
            const std::string& getName() const override;
        };
        BY(CLASS(cMemory, baseObj, wType))

    public:
        /** @return nullptr if @p it has never met C. */
        static me* get(const obj& it);
        /** @brief makes one if there is nothing. */
        static me& of(obj& it);
        /** @brief gives @p it its own memory, if it shares one with the object it was copied from. */
        static void split(obj& it);

    public:
        void* getAddr() const;
        nbool isOwned() const;
        /** @return whether it stands for NULL which C gave. */
        nbool isNul() const;

        /** @brief stands for what C has. */
        void bind(void* addr);
        /** @brief owns memory filled with 0, unless it stands for something already. */
        void alloc(size_t size);

        /** @return what the object would be in C when both were the same at the last time.
         *          comparing with it tells which side has been changed since then. */
        std::vector<nuchar>& getSnapshot();

        const baseObj& getOrigin() const override;

    private:
        void* _addr = nullptr;
        nbool _isBound = false;
        std::vector<nuchar> _bytes;
        std::vector<nuchar> _snapshot;
    };
} // namespace by
