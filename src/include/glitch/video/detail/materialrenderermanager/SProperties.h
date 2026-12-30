#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail { namespace materialrenderermanager {
// size not seen
struct SProperties {
    SProperties() {}
    int m_unk_0; // insert() stores 0
    int m_unk_4; // -1
    unsigned short m_unk_8; // 0x11
};
}}}}
