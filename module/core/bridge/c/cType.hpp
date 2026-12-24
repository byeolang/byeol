/// @file
#pragma once

#include "core/ast/node.hpp"
#include "core/common.hpp"
#include <functional>
#include <set>

namespace by {

    class cNames;
    class cMarshaler;
    class obj;
    typedef std::vector<const cMarshaler*> cMarshalers;

    /** @ingroup core
     *  @brief which way a value goes. it decides how strict the match is.
     */
    enum cFlow {
        TO_C,     // like a param.
        FROM_C,   // like a returned value.
        BOTH_WAYS // like a field.
    };

    /** @ingroup core
     *  @brief a type of C, which was read from a declaration
     *  @details it's to C what @ref ntype is to byeol: it knows which types of byeol it can be converted with, by
     *  holding @ref cMarshaler "marshalers". to support another type of C, derive from this.
     *
     *  this is immutable, so it's shared by everyone who refers to it.
     */
    class _nout cType: public instance {
        BY(ADT(cType, instance))

    public:
        /** @return how it's written in C. */
        virtual std::string toStr() const = 0;

        /** @return invalid one if its size isn't known, which is the default. */
        virtual nativeType getNative() const;

        /** @brief replaces names inside of this with what they mean. an unknown name stays as it is.
         */
        virtual tstr<cType> resolve(const cNames& names) const;

        /** @return what it becomes as a param. C regards some types as pointers there. */
        virtual tstr<cType> toParam(nbool isConst) const;

        /** @return the pointer which 'def' bound to this holds, or null if 'def' can't be a handle of this. */
        virtual tstr<cType> toHandle() const;

        /** @brief visits each part which can be changed alone.
         *  @param at where this is, in bytes. */
        virtual void eachPart(ncnt at, const std::function<void(ncnt at, ncnt len)>& func) const;

        /** @return a name inside of this which nobody knows, or empty. */
        std::string getUnknown() const;

        /** @return whether bytes can be written to what a pointer to this has. */
        virtual nbool isBytes() const;

        /** @brief adds functions that every `def` which stands for this has. */
        virtual void addHelpers(obj& def) const;

        /** @brief compares without `const`. */
        virtual nbool isSame(const cType& rhs) const;

        /** @return nullptr if @p mgd can't be converted with this at @p flow. */
        const cMarshaler* getMarshaler(const node& mgd, cFlow flow) const;

        /** @return the name of the type of byeol to recommend, or empty if nothing can be. */
        std::string getFit(cFlow flow) const;
        /** @return what to say in an error when no type matches. */
        virtual std::string getHint(cFlow flow) const;

    protected:
        friend class cArrType;
        friend class cFuncType;
        friend class cPtrType;
        friend class cStructType;
        /** @param seen structs which were searched already. they can point to each other. */
        virtual std::string _findUnknown(std::set<std::string>& seen) const;
        /** @return in the order to try. there is nothing by default. */
        virtual const cMarshalers& _getMarshalers() const;
    };

    /** @ingroup core
     *  @brief one declaration of C, like `int abs(int n)`
     */
    struct _nout cDecl {
        std::string name; // empty if it only defines a struct.
        tstr<cType> type;
        nbool isTypedef;
        nbool isConst = false;
    };

    typedef std::vector<cDecl> cDecls;
} // namespace by
