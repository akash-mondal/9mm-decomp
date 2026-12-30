#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/SGUISpriteFrame.h"

namespace glitch { namespace gui {
// size about 0x10 (never allocated alone)
struct SGUISprite {

    std::vector<glitch::gui::SGUISpriteFrame, glitch::core::SAllocator<glitch::gui::SGUISpriteFrame> > m_unk_0; // +0x0
    unsigned int m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::gui::SGUISprite, 0x10); // estimated
AT(glitch::gui::SGUISprite, m_unk_0, 0x0);
AT(glitch::gui::SGUISprite, m_unk_C, 0xC);
