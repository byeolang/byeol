#include "frontend/frontendStacker.hpp"
#include "frontend/cli.hpp"
#include "frontend/flags.hpp"

namespace by {
    BY(DEF_ME(frontendStacker))

    me::frontendStacker(cli& c): super("byeol"), _cli(c) {}

    void me::_initFlags(flags& tray) const {
        tray.push_back(new bufferSrcFlag(_cli));
        tray.push_back(new byeolHelpFlag());
        tray.push_back(new byeolVerFlag());
        tray.push_back(new verboseFlag(_cli));
        tray.push_back(new logStructureFlag(_cli));
        tray.push_back(new fileFlag(_cli));
        tray.push_back(new dirFlag(_cli));
    }

    cmdResult me::_onNoCommand() { return cmdResult::exit(_cli.eval()); }
}
