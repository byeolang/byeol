#include "core/builtin/ctype.hpp"

namespace by {

    obj* makeCtypePod() {
        scope& shares = *new scope();
        shares.add("int64", new cInt64());
        shares.add("uint64", new cUint64());
        shares.add("float64", new cFloat64());
        shares.add("ptr", new cPtr());
        shares.add("buf", new cBuf());
        return new obj(shares);
    }
} // namespace by
