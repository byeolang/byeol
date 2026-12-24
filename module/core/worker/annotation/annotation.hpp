/// @file
#pragma once

#include "core/ast/args.hpp"
#include "core/ast/src.hpp"

namespace by {

    class errReport;

    /** @ingroup core
     *  @brief metadata written on the line right above a definition, like `:name("arg")`
     *  @details derive from this to add an annotation. the parser finds it by @ref getName(), so nothing else
     *  has to be registered.
     *
     *  every argument is a literal, because an annotation is applied while the source is parsed.
     */
    class _nout annotation: public instance {
        BY(ADT(annotation, instance))

    public:
        /**
         * @brief makes an annotation by its name
         * @return nullptr if there is no such annotation
         */
        static me* make(const std::string& name);

    public:
        /** @return the name without the leading colon */
        virtual const std::string& getName() const = 0;

        /**
         * @brief applies this to the definition beneath
         * @param def the definition. it's already complete, including its children.
         *            nobody owns it yet, so binding it to a local @ref tstr frees it.
         * @return the definition to use from now on, which can be another one than @p def.
         *         if it fails, it adds errors to @p rpt and returns nullptr.
         */
        virtual node* annotate(node& def, errReport& rpt) const = 0;

        const args& getArgs() const;
        void setArgs(const args& new1);
        const src& getSrc() const;
        void setSrc(const src& new1);

    private:
        tstr<args> _args;
        tstr<src> _src;
    };

    typedef tnarr<annotation, strTactic> annotations;
} // namespace by
