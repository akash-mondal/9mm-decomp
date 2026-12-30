#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x50 (never allocated alone)
struct EmitterInfoXML {

    int m_unk_0; // +0x0
    glitch::core::stringw *m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    bool m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    bool m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    bool m_unk_44; // +0x44
    int m_unk_48; // +0x48
    glitch::core::stringw *m_unk_4C; // +0x4C
};
}
SIZE_IS(vox::EmitterInfoXML, 0x50); // estimated
AT(vox::EmitterInfoXML, m_unk_0, 0x0);
AT(vox::EmitterInfoXML, m_unk_28, 0x28);
AT(vox::EmitterInfoXML, m_unk_4C, 0x4C);
