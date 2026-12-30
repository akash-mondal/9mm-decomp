#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x24 (never allocated alone)
struct VoxMSWavSubDecoder {
    void GoToNextDataChunk(); // 0x1f240c

    char pad_0[4]; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    char pad_10[16]; // +0x10
    int m_unk_20; // +0x20
};
}
SIZE_IS(vox::VoxMSWavSubDecoder, 0x24); // estimated
AT(vox::VoxMSWavSubDecoder, m_unk_4, 0x4);
AT(vox::VoxMSWavSubDecoder, m_unk_20, 0x20);
