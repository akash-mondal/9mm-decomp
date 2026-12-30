#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x814
struct PacketData {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[2060]; // +0x8
};
SIZE_IS(PacketData, 0x814);
AT(PacketData, m_unk_0, 0x0);
AT(PacketData, m_unk_4, 0x4);
