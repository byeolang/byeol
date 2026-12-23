#include "frontend/flags/byeolHelpFlag.hpp"
#include "frontend/cli.hpp"

namespace by {

    BY(DEF_ME(byeolHelpFlag))

    const nchar* me::getDescription() const {
        return R"DESC(
    show help documents.
    list all of available options and description for how to use them.)DESC";
    }

    std::string me::_getHeader(const stacker&) const { return "Usage: byeol <option> <file or directory path>\n"; }
}
