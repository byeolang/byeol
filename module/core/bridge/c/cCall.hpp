/// @file
#pragma once

#include "core/common.hpp"
#include <cstddef>
#include <functional>

namespace by {

    /** @ingroup core
     *  @brief one crossing between byeol and C, and what has to live during it
     */
    class _nout cCall {
        BY(ME(cCall))

    public:
        cCall() = default;
        cCall(const me& rhs) = delete;
        me& operator=(const me& rhs) = delete;

    public:
        /** @return memory filled with 0. it's released with this. */
        void* alloc(size_t size);

        /** @brief reserves what to do right after the function returned, like copying the result back. */
        void addAfter(const std::function<nbool()>& after);
        /** @return false if one of them failed. */
        nbool runAfters();

        /**
         * @brief calls a function of C
         * @return false if a callback failed while it was running.
         */
        nbool run(const nativeCall& func, void* addr, void* ret, void** args);

        /** @return whether a callback has failed under the function of C which is running now. */
        static nbool hasFailed();
        /** @return always false. */
        static nbool fail();

    private:
        std::vector<std::unique_ptr<std::max_align_t[]>> _mems;
        std::vector<std::function<nbool()>> _afters;
    };
} // namespace by
