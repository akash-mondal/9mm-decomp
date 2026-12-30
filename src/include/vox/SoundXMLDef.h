#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x4C (never allocated alone)
struct SoundXMLDef {
    SoundXMLDef()
        : m_unk_0(0), m_unk_4(0), m_unk_8(0), m_unk_C(0), m_unk_10(0),
          m_unk_14(-1), m_unk_15(0), m_unk_16(0), m_unk_17(false),
          m_unk_18(100.0f), m_unk_1C(5000.0f), m_unk_20(1.0f),
          m_unk_24(1.0f), m_unk_28(1.0f), m_unk_2C(1.0f), m_unk_30(false),
          m_unk_34(1.0f), m_unk_38(1.0f), m_unk_3C(1.0f), m_unk_40(false),
          m_unk_44(0), m_unk_48(0) {}
    HEADER_INLINE ~SoundXMLDef(); // 0x1dadc2

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char *m_unk_8; // +0x8
    char *m_unk_C; // +0xC
    int m_unk_10; // +0x10
    char m_unk_14; // +0x14
    char m_unk_15; // +0x15
    char m_unk_16; // +0x16
    bool m_unk_17; // +0x17
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    bool m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    bool m_unk_40; // +0x40
    int m_unk_44; // +0x44
    char **m_unk_48; // +0x48
};
}
SIZE_IS(vox::SoundXMLDef, 0x4C); // estimated
AT(vox::SoundXMLDef, m_unk_0, 0x0);
AT(vox::SoundXMLDef, m_unk_20, 0x20);
AT(vox::SoundXMLDef, m_unk_48, 0x48);
