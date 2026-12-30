#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x20 (never allocated alone)
struct SEvent {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    glitch::gui::IGUIElement *m_iguiElement; // +0x8
    glitch::gui::CGUIModalScreen *m_cguiModalScreen; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    float m_unk_18; // +0x18
    unsigned int m_unk_1C; // +0x1C
};
}
SIZE_IS(glitch::SEvent, 0x20); // estimated
AT(glitch::SEvent, m_unk_0, 0x0);
AT(glitch::SEvent, m_unk_10, 0x10);
AT(glitch::SEvent, m_unk_1C, 0x1C);
