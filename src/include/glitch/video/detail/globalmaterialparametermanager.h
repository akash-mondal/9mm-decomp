#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size not seen
struct globalmaterialparametermanager {
    struct SEmptyBase;
    struct SPropeties;
    struct SValueTraits;
    // size not seen
    struct SEmptyBase {
    };
    // size not seen
    struct SPropeties {
        SPropeties() {}
        int m_unk_0; // insert() stores 1
    };
    // size not seen
    struct SValueTraits {
    };
};
}}}
