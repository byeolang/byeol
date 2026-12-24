#include "core/bridge/c/parse/cLexer.hpp"
#include <set>

namespace by {

    BY(DEF_ME(cLexer))

    nbool cToken::is(const nchar* it) const { return type != END && text == it; }

    namespace {
        nbool _isIgnored(const std::string& name) {
            // calling conventions are the same on 64bit, which is all byeol supports.
            static const std::set<std::string> inner = {"extern", "register", "auto", "inline", "__inline",
                "__inline__", "restrict", "__restrict", "__restrict__", "volatile", "__volatile__", "__extension__",
                "__cdecl", "_cdecl", "__stdcall", "_stdcall", "__fastcall", "WINAPI", "WINAPIV", "CALLBACK", "APIENTRY",
                "WINUSERAPI", "WINBASEAPI", "WINGDIAPI", "GLAPI"};
            return inner.count(name) > 0;
        }

        nbool _isNamed(nchar it) { return isalnum((nuchar) it) || it == '_'; }

        size_t _skipComment(const std::string& src, size_t n) {
            nbool isLine = src.compare(n, 2, "//") == 0;
            WHEN(!isLine && src.compare(n, 2, "/*") != 0) .ret(n);
            size_t end = isLine ? src.find('\n', n) : src.find("*/", n + 2);
            WHEN(end == std::string::npos) .ret(src.size());
            return isLine ? end : end + 2;
        }
    } // namespace

    std::vector<cToken> me::lex(const std::string& src) {
        std::vector<cToken> ret;
        for(size_t n = 0; n < src.size();) {
            size_t end = _skipComment(src, n);
            if(end == n && isspace((nuchar) src[n])) end++;
            if(end != n) {
                n = end;
                continue;
            }

            cToken::kind type = cToken::MARK;
            if(_isNamed(src[n])) {
                type = isdigit((nuchar) src[n]) ? cToken::NUM : cToken::NAME;
                while(end < src.size() && _isNamed(src[end]))
                    end++;
            } else end += src.compare(n, 3, "...") == 0 ? 3 : 1;

            std::string text = src.substr(n, end - n);
            if(type != cToken::NAME || !_isIgnored(text)) ret.push_back({type, text, (nint) n + 1});
            n = end;
        }
        ret.push_back({cToken::END, "", (nint) src.size() + 1});
        return ret;
    }
} // namespace by
