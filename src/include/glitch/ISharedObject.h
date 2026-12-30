#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x14 (never allocated alone), from glitch::ISharedObject<glitch::io::CFile>
template<typename T0> struct ISharedObject {
    HEADER_INLINE void drop() const; // 0x32a586

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    bool m_unk_10; // +0x10
    char pad_11[3]; // +0x11
};
}
