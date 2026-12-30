#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x18 (never allocated alone)
struct DriverBuffer {

    void *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    bool m_unk_14; // +0x14
    char pad_15[3]; // +0x15
};
}
SIZE_IS(vox::DriverBuffer, 0x18); // estimated
AT(vox::DriverBuffer, m_unk_0, 0x0);
AT(vox::DriverBuffer, m_unk_C, 0xC);
AT(vox::DriverBuffer, m_unk_14, 0x14);
