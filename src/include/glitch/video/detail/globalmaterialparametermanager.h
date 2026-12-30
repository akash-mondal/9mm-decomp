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
        SPropeties() : m_unk_0(1) {}
        template<typename T> void onRemove(T &) {}
        int m_unk_0; // insert() stores 1
    };
    // size not seen
    struct SValueTraits {
        static bool isSet(const glitch::video::SShaderParameterDef &def) { return def.m_data; }
    };
};
}}}
