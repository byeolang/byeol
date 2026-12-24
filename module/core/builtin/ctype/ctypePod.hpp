/// @file
#pragma once

#include "core/ast/obj.hpp"

namespace by {

    /** @ingroup core
     *  @brief makes the pod `ctype`, which has the types of C that byeol doesn't have
     *  @details types smaller than these aren't here, because `int` and `byte` hold them without loss.
     */
    _nout obj* makeCtypePod();
} // namespace by
