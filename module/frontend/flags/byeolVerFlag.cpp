#include "frontend/flags/byeolVerFlag.hpp"
#include "frontend/cli.hpp"

namespace by {

    BY(DEF_ME(byeolVerFlag))

    const nchar* me::getDescription() const {
        return R"DESC(
    show current version of frontend cli client.)DESC";
    }

    cmdResult me::run(const flagArgs&, stacker&) {
        std::stringstream ss;
        ss << "🌟 'byeol' " << buildFeature::version::get() << "\n"
           << "Built on " << buildFeature::date::get() << " (git " << buildFeature::version::getCommitHash() << ", "
           << buildFeature::config::getName() << ", " << buildFeature::platform::getArchBits() << "-bit)\n"
           << "© 2010-" << buildFeature::date::getYear()
           << " Taehun Lee(kniz) and contributors. All rights reserved.\n";

        return cmdResult::success(ss.str());
    }
}
