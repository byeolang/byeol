/// @file
#pragma once

#include "core/ast/closure.hpp"
#include "core/bridge/c/bind/cSignature.hpp"
#include <atomic>
#include <thread>

namespace by {

    class cCall;

    /** @ingroup core
     *  @brief a function of byeol which C can call by its address
     *  @details C can keep the address for as long as it wants and never tells when it's done. so this is never
     *  released. passing the same function of the same object again reuses it.
     */
    class _nout cCallback {
        BY(ME(cCallback))

    public:
        /**
         * @param type has to be resolved.
         * @return nullptr if it fails. an exception has been added then.
         */
        static me* of(const closure& func, const cFuncType& type);

        /** @brief adds an exception if C called byeol on another thread since the last check. */
        static void reportWrongThread();

    public:
        ~cCallback();

    public:
        void* getAddr() const;

    private:
        cCallback(const closure& func, const cSignature& sign);

        void _onCall(void* ret, void** args);
        nbool _run(void* ret, void** args);

    private:
        static inline std::atomic<nbool> _isWrongThread = false;
        tstr<closure> _func;
        cSignature _sign;
        std::thread::id _thread;
        nativeClosure _native;
        // what C got at the last time can be an address, which has to be alive after the function returns:
        str _returned;
        std::unique_ptr<cCall> _returning;
    };
} // namespace by
