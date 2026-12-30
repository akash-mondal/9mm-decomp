#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x8 (never allocated alone)
struct ISceneNodeFactory {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::scene::ISceneNodeFactory, 0x8); // estimated
AT(glitch::scene::ISceneNodeFactory, m_unk_0, 0x0);
AT(glitch::scene::ISceneNodeFactory, m_unk_4, 0x4);
