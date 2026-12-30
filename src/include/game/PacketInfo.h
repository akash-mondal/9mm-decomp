#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct PacketInfo {

    unsigned int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(PacketInfo, 0x8);
AT(PacketInfo, m_unk_0, 0x0);
AT(PacketInfo, m_unk_4, 0x4);
