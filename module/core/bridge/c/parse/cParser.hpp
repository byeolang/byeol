/// @file
#pragma once

#include "core/bridge/c/cType.hpp"
#include "core/bridge/c/parse/cLexer.hpp"

namespace by {

    /** @ingroup core
     *  @brief reads declarations of C, as they are written in a header
     *  @details it's not the whole C. it reads functions, typedefs, structs and enums without running the preprocessor.
     *  what byeol can't bind, like a union, is an error with the reason.
     *
     *  names of types aren't checked here, because their definitions can be written elsewhere.
     */
    class _nout cParser {
        BY(ME(cParser))

    public:
        cParser(const std::string& src);

    public:
        /** @return empty if it fails. */
        cDecls parse();

        /** @return why it failed, or empty. */
        const std::string& getErr() const;

    private:
        nbool _parseDecl(cDecls& to);
        /** @brief parses names which share @p base, like `a, *b` of `int a, *b`. */
        nbool _parseNames(cDecls& to, tstr<cType> base, nbool isConst, nbool isTypedef);
        tstr<cType> _parseBase(nbool& isConst);
        tstr<cType> _parseStruct();
        tstr<cType> _parseEnum();
        nbool _parseFields(cDecls& to);

        /** @brief parses what comes with a name, like `*x[3]` of `int *x[3]`.
         *  @param isConst whether the base type is const. it becomes whether the declared one is.
         */
        nbool _parseDeclarator(cDecl& to, nbool& isConst);
        nbool _parseNamed(cDecl& to);
        nbool _parseNested(cDecl& to);
        nbool _parseFuncSuffix(cDecl& to);
        nbool _parseArrSuffixes(cDecl& to);
        nbool _parseParams(cDecls& to, nbool& isVariadic);

        nbool _isStartOfNested() const;
        const cToken& _get() const;
        /** @brief moves to the next one if the current one is @p mark. */
        nbool _take(const nchar* mark);
        nbool _expect(const nchar* mark);
        std::string _takeName();
        nbool _isAttribute() const;
        nbool _skipAttributes();
        nbool _skipPair(const nchar* open, const nchar* close);

        /** @return always false. */
        nbool _fail(const std::string& why);
        /** @return always null. */
        tstr<cType> _failType(const std::string& why);

    private:
        std::vector<cToken> _tokens;
        size_t _now;
        nint _depth;
        std::string _err;
    };
} // namespace by
