#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace {
// size about 0x24 (never allocated alone)
struct IMappedWholeLoading {
    virtual ~IMappedWholeLoading(); // slot +0x00 0x3c6028
    virtual bool preprocess(); // slot +0x08 0x3c5fc2
    virtual bool process(glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char); // slot +0x0C 0x3c612c

    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    char pad_20[1]; // +0x20
    bool m_unk_21; // +0x21
};
}}}
SIZE_IS(glitch::video::IMappedWholeLoading, 0x24); // estimated
AT(glitch::video::IMappedWholeLoading, m_unk_8, 0x8);
AT(glitch::video::IMappedWholeLoading, m_unk_18, 0x18);
AT(glitch::video::IMappedWholeLoading, m_unk_21, 0x21);
