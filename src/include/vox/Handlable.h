#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x14 (never allocated alone)
struct Handlable {
    HEADER_INLINE virtual ~Handlable() HEADER_EMPTY_BODY // slot +0x00 0x1d5928
    virtual void Retain(); // slot +0x08 0x1cf3d4
    virtual void Release(); // slot +0x0C 0x1cf3a0

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    unsigned int m_unk_10; // +0x10
};
}
SIZE_IS(vox::Handlable, 0x14); // estimated
AT(vox::Handlable, m_unk_4, 0x4);
AT(vox::Handlable, m_unk_10, 0x10);
