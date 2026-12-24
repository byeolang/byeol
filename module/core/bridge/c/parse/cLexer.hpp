/// @file
#pragma once

#include "core/common.hpp"

namespace by {

    /** @ingroup core
     *  @brief a word of a declaration of C
     */
    struct _nout cToken {
        enum kind {
            NAME,
            NUM,
            MARK, // one character, or `...`
            END
        };

        nbool is(const nchar* it) const;

        kind type;
        std::string text;
        nint col; // starts from 1.
    };

    /** @ingroup core
     *  @brief splits a declaration of C into words
     *  @details comments, and words which don't change the meaning for byeol such as `extern`, are dropped.
     */
    struct _nout cLexer {
        /** @return it always has END at the last. */
        static std::vector<cToken> lex(const std::string& src);
    };
} // namespace by
