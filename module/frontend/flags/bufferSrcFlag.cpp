#include "frontend/flags/bufferSrcFlag.hpp"
#include <iostream>
#include "frontend/cli.hpp"

namespace by {

    BY_DEF_ME(bufferSrcFlag)

    me::bufferSrcFlag(cli& c): _cli(c) {}

    const nchar* me::getName() const { return "-s, --script '<source code>'"; }

    const nchar* me::getDescription() const {
        return R"DESC(
    programming script can passed in as a string with this flag.
    and of course you can input newline and quote with escape sequence just like \'.)DESC";
    }

    const strings& me::_getRegExpr() const {
        static strings inner{"^\\-s", "^\\--script$"};
        return inner;
    }

    ncnt me::getArgCount() const { return 1; }

    me::res me::_onTake(const flagArgs& tray, stacker&) {
        if(tray.size() < 2) return BY_E("invalid flagArgument size < 2"), EXIT_PROGRAM;

        _cli.getInterpreter().getParser().addSupply(*new bufSupply(tray[1]));
        return MATCH;
    }
}
