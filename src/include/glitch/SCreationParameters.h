#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/dimension2d.h"

namespace glitch {
// size about 0x58 (never allocated alone)
struct SCreationParameters {
    HEADER_INLINE SCreationParameters(); // 0x2f370c

    int m_unk_0; // +0x0
    glitch::core::dimension2di m_unk_4; // +0x4, the size of the screen
    unsigned char m_unk_C; // +0xC
    unsigned char m_unk_D; // +0xD
    bool m_unk_E; // +0xE
    bool m_unk_F; // +0xF
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    bool m_unk_24; // +0x24
    bool m_unk_25; // +0x25
    bool m_unk_26; // +0x26
    glitch::IEventReceiver *m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    bool m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    const char *m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    int m_unk_54; // +0x54
};
}
SIZE_IS(glitch::SCreationParameters, 0x58); // estimated
AT(glitch::SCreationParameters, m_unk_0, 0x0);
AT(glitch::SCreationParameters, m_unk_25, 0x25);
AT(glitch::SCreationParameters, m_unk_54, 0x54);
