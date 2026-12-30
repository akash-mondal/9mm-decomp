#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace {
// size about 0x24 (never allocated alone)
struct CPerLevelRemapLoading {
    virtual ~CPerLevelRemapLoading(); // slot +0x00 0x3c6004
    virtual bool preprocess(); // slot +0x08 0x3c6218
    virtual int process(glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char); // slot +0x0C 0x3c62a4

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    glitch::video::SMapTextureWrite *m_mapTextureWrite; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    bool m_unk_20; // +0x20
    bool m_unk_21; // +0x21
    char pad_22[2]; // +0x22
};
}}}
SIZE_IS(glitch::video::CPerLevelRemapLoading, 0x24); // estimated
AT(glitch::video::CPerLevelRemapLoading, m_unk_4, 0x4);
AT(glitch::video::CPerLevelRemapLoading, m_unk_14, 0x14);
AT(glitch::video::CPerLevelRemapLoading, m_unk_21, 0x21);
