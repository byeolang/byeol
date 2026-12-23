#include "frontend/cli.hpp"
#include <algorithm>
using namespace by;

namespace by {

    BY(DEF_ME(cli))

    me::cli(): me(*new errReport()) {}

    me::cli(errReport& rpt): super(*new errReport()), _stacker(*this) {}

    me::cli(const me& rhs):
        super(rhs), _rpt(rhs._rpt), _interpreter(rhs._interpreter), _starter(rhs._starter), _stacker(*this) {}

    namespace {
        nbool _isWhiteSpace(const std::string& it) {
            for(nchar c: it)
                WHEN(!std::isspace(static_cast<unsigned char>(c))) .ret(false);

            return true;
        }

        strings _refineFlagArgs(flagStrs& a) {
            for(nidx n = a.len() - 1; n >= 0; n--)
                if(_isWhiteSpace(a[n].get())) a.del(n);

            strings ret;
            for(const auto& f: a)
                ret.push_back(f.get());
            return ret;
        }
    }

    interpreter& me::getInterpreter() { return _interpreter; }

    starter& me::getStarter() { return _starter; }

    programRes me::_onWork() {
        flagStrs& a = getTask() OR.ret(programRes{errReport(), BY_INDEX_ERROR});
        strings converted = _refineFlagArgs(a);

        _interpreter.rel();
        _starter.rel();
        programRes ret{getReport(), 0};

        cmdResult res = _stacker.work(converted);
        ret.res = res.getStatus();
        WHEN(res.getCode().empty()) .ret((std::cout << res.getMessage(), ret));
        ret.rpt->add(nerr::newErr(UNKNOWN_OPTION, res.getMessage().c_str()));
        ret.rpt->log();
        ret.res = -1;
        return ret;
    }

    nint me::eval() {
        errReport& rpt = getReport();
        // apply flags after evaluation. add them: flags such as -S already set theirs.
        _interpreter.setReport(rpt).addFlag(getFlag());
        _starter.addFlag(starter::DUMP_ON_EX).setReport(rpt);

        {
            defaultSigZone<interpreter> zone(_interpreter);
            _interpreter.work();
        }
        WHEN(!_interpreter.isVerified()) .ret(-1);

        str res;
        {
            defaultSigZone<starter> zone(_starter);
            res = _starter.setTask(_interpreter.getSubPod()).work();
        }

        nint ret = 0;
        if(res) {
            if(res->isSub<nInt>()) ret = *res->cast<nint>();
            else if(res->isSub<baseErr>()) ret = -1;
        }

#ifdef __EMSCRIPTEN__
        // I don't know the detail reason but if user doesn't put '\n' at the
        // end, the line won't be printed.
        std::cout << "\n";
#endif
        return ret;
    }
} // namespace by
