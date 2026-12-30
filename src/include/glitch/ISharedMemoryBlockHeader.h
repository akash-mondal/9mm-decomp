#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x24 (never allocated alone), from glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialRenderer>
template<typename T0> struct ISharedMemoryBlockHeader {
    HEADER_INLINE void drop() const; // 0x11737a

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[6]; // +0x8
    unsigned short m_unk_E; // +0xE
    bool m_unk_10; // +0x10
    char pad_11[7]; // +0x11
    int m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    int m_unk_20; // +0x20
};
}
