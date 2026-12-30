#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size not seen
struct material_renderer_manager {
    struct STechniqueList;
    // size about 0x4 (never allocated alone)
    struct STechniqueList {

        int m_unk_0; // +0x0
    };
};
}}}
SIZE_IS(glitch::video::detail::material_renderer_manager::STechniqueList, 0x4); // estimated
AT(glitch::video::detail::material_renderer_manager::STechniqueList, m_unk_0, 0x0);
