/// @file
#pragma once

#include "flagStacker.hpp"
#include "frontend/common/dep.hpp"

namespace by {

    struct cli;

    /** @ingroup frontend
     *  @brief Flag for displaying command-line interface help information
     *  @details This flag, when activated, outputs a description of all available CLI flags
     *           and their functionalities. It typically terminates the program after displaying help.
     *  @code
     *      // Example usage:
     *      // frontend --help
     *      // frontend -h
     *  @endcode
     */
    class byeolHelpFlag: public helpFlag {
        BY(ME(byeolHelpFlag, helpFlag))

    public:
        const nchar* getDescription() const override;

    protected:
        std::string _getHeader(const stacker& s) const override;
    };
}
