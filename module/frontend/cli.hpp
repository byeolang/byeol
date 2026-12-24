/// @file
#pragma once

#include "frontend/frontendStacker.hpp"
#include "frontend/common/dep.hpp"

struct cliTest;

namespace by {

    struct programRes {
        tstr<errReport> rpt;
        nint res;
    };

    /** @ingroup frontend
     *  @brief Command-line interface for frontend language system
     *  @details Core class of the frontend module. Uses @ref interpreter from the core module
     *  to parse, verify, and evaluate code, coordinating appropriate classes for these
     *  processes. Rather than implementing algorithms itself, cli orchestrates well-designed
     *  classes.
     *
     *  Receives user-entered arguments to the CLI program as parameters and parses them to
     *  perform additional commands. See the `flags` folder for details.
     *
     *  @section core_algorithm Core algorithm
     *  When user calls eval() with flagArgs parameter, execution proceeds as follows:
     *  1. Create interpreter, @ref errReport, @ref starter objects
     *  2. Set flags on interpreter and starter (refers to @ref worker flags, different from
     *     cli's @ref flag. See worker for details)
     *  3. Parse flagArgs to perform preliminary work (executed by calling `take()` on flag
     *     object)
     *  4. Execute interpreter
     *  5. Check interpretation results. If issues exist, output results and terminate
     *  6. If no issues, put verified AST into starter and execute
     *  7. Return starter's result
     */
    typedef tnarr<nStr> flagStrs;
    // msvc can't compile ttype<flagStrs> while flagStrs is incomplete. sizeof completes it first.
    static_assert(sizeof(flagStrs) > 0);

    struct cli: public tworker<programRes, flagStrs> {
        typedef tworker<programRes, flagStrs> __super26;
        BY(CLASS(cli, __super26));
        friend struct ::cliTest;

    public:
        cli();
        cli(errReport& rpt);
        /** the copy gets a stacker of its own, whose flags refer to the copy. */
        cli(const me& rhs);

    public:
        interpreter& getInterpreter();
        const interpreter& getInterpreter() const BY_CONST_FUNC(getInterpreter());
        starter& getStarter();
        const starter& getStarter() const BY_CONST_FUNC(getStarter());

        /** @brief runs the sources the flags gave. @return the exit code of the program. */
        nint eval();

    protected:
        programRes _onWork() override;

    private:
        tstr<errReport> _rpt;
        interpreter _interpreter;
        starter _starter;
        frontendStacker _stacker;
    };
} // namespace by
