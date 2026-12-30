#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct SGUISpriteFrame {

    unsigned int m_unk_0; // +0x0
    unsigned int m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::gui::SGUISpriteFrame, 0x8); // estimated
AT(glitch::gui::SGUISpriteFrame, m_unk_0, 0x0);
AT(glitch::gui::SGUISpriteFrame, m_unk_4, 0x4);
