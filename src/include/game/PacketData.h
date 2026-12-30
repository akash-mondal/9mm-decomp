#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x814
struct PacketData {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    unsigned char m_unk_C; // +0xC
    char pad_D[3]; // +0xD
    unsigned char m_unk_10[2048]; // +0x10
    unsigned char m_unk_810; // +0x810
    char pad_811[3]; // +0x811
};
SIZE_IS(PacketData, 0x814);
AT(PacketData, m_unk_0, 0x0);
AT(PacketData, m_unk_4, 0x4);
