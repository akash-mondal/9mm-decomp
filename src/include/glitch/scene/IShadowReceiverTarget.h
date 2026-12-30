#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace scene {
// size about 0x20 (never allocated alone)
struct IShadowReceiverTarget {

    int m_unk_0; // +0x0
    char pad_4[16]; // +0x4
    glitch::scene::CCameraSceneNode *m_cameraSceneNode; // +0x14
    char pad_18[4]; // +0x18
    glitch::video::SColor m_color; // +0x1C
};
}}
SIZE_IS(glitch::scene::IShadowReceiverTarget, 0x20); // estimated
AT(glitch::scene::IShadowReceiverTarget, m_unk_0, 0x0);
AT(glitch::scene::IShadowReceiverTarget, m_color, 0x1C);
