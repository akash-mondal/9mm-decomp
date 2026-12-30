#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace gui {
// size about 0x10 (never allocated alone)
struct SGUISprite {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    int m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::gui::SGUISprite, 0x10); // estimated
AT(glitch::gui::SGUISprite, m_unk_0, 0x0);
AT(glitch::gui::SGUISprite, m_unk_C, 0xC);
