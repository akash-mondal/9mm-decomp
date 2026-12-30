#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0xC (never allocated alone)
struct StreamMemoryBufferParams {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    bool m_unk_9; // +0x9
    char pad_A[2]; // +0xA
};
}
SIZE_IS(vox::StreamMemoryBufferParams, 0xC); // estimated
AT(vox::StreamMemoryBufferParams, m_unk_0, 0x0);
AT(vox::StreamMemoryBufferParams, m_unk_9, 0x9);
