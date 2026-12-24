#pragma once

#include "core/builtin/ctype.hpp"
#include "test/byeolIntegTest.hpp"

/** @brief evaluates code with functions of `testclib`, which is built from `test/clib`. */
struct cBindingTest: public byeolIntegTest {
    /**
     * @param decls what goes in `:clib("testclib") def lib`.
     * @param others definitions out of it.
     * @return what @p expr is as a string, or the message of the last error.
     */
    std::string eval(const std::string& decls, const std::string& expr, const std::string& others = "") {
        _src = others + ":clib(\"testclib\")\ndef lib\n" + decls + "\nfoo() str\n    ret (" + expr +
            ") as str\nmain() int\n    out = foo()\n    0\nout := \"none\"\n";
        make().parse(_src.c_str()).shouldVerified(true);
        run();
        if(getReport()) return (*getReport().last())->getMsg();
        const by::nStr* out = getSubPod()->sub<by::nStr>("out");
        return out ? out->get() : "<null>";
    }

    void expectErr(const std::string& decls, const std::string& expr, by::errCode code) {
        eval(decls, expr);
        EXPECT_TRUE(getReport().inErr(code)) << expr;
    }

    /** @brief @p decls should fail before main() runs, with a message having @p msg. */
    void expectWrong(const std::string& decls, by::errCode code, const std::string& msg,
        const std::string& others = "") {
        _src = others + ":clib(\"testclib\")\ndef lib\n" + decls + "\nmain() int: 0\n";
        make().negative().parse(_src.c_str());
        EXPECT_TRUE(getReport()) << decls;
        by::nbool isFound = false;
        std::string msgs;
        for(const auto& each: getReport()) {
            const by::baseErr& e = *each;
            isFound = isFound || (e.getErrCode() == code && e.getMsg().find(msg) != std::string::npos);
            msgs += e.getMsg() + "\n";
        }
        EXPECT_TRUE(isFound) << decls << msgs;
    }

private:
    std::string _src;
};
