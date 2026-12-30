#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x2C (never allocated alone)
struct NativeChunks {

    float m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[12]; // +0x8
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    unsigned short m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
};
}
SIZE_IS(vox::NativeChunks, 0x2C); // estimated
AT(vox::NativeChunks, m_unk_0, 0x0);
AT(vox::NativeChunks, m_unk_1C, 0x1C);
AT(vox::NativeChunks, m_unk_28, 0x28);
