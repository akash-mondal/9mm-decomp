#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x6 (never allocated alone)
struct FmtExtendedInfos {

    char pad_0[2]; // +0x0
    unsigned short m_unk_2; // +0x2
    short m_unk_4; // +0x4
};
}
SIZE_IS(vox::FmtExtendedInfos, 0x6); // estimated
AT(vox::FmtExtendedInfos, m_unk_2, 0x2);
AT(vox::FmtExtendedInfos, m_unk_4, 0x4);
