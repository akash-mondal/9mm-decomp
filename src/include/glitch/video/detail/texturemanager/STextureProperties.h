#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail { namespace texturemanager {
// size not seen
struct STextureProperties {
    STextureProperties() : m_unk_4(0x24) {}
    template<typename T> void onRemove(T &) {}
    glitch::core::stringc m_unk_0;
    int m_unk_4; // insert() stores 0x24
};
}}}}
