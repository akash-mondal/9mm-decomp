#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x18 (never allocated alone)
struct GroupInfos {

    int m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
}
SIZE_IS(vox::GroupInfos, 0x18); // estimated
AT(vox::GroupInfos, m_unk_0, 0x0);
AT(vox::GroupInfos, m_unk_C, 0xC);
AT(vox::GroupInfos, m_unk_14, 0x14);
