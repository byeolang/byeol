/// @file
#pragma once

#include "flagStacker.hpp"
#include "frontend/common/dep.hpp"

namespace by {

    struct cli;

    /** @ingroup frontend
     *  @brief Flag for displaying application version information
     *  @details When this flag is activated, the program outputs details about its
     *           version, build date, and other relevant build information, then terminates.
     *  @code
     *      // Example usage:
     *      // frontend --version
     *  @endcode
     */
    class byeolVerFlag: public verFlag {
        BY(ME(byeolVerFlag, verFlag))

    public:
        const nchar* getDescription() const override;
        cmdResult run(const flagArgs& tray, stacker& s) override;
    };
}
