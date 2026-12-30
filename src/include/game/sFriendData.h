#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct sFriendData {

    std::string m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    bool m_unk_5[3]; // +0x5
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(sFriendData, 0x10);
AT(sFriendData, m_unk_0, 0x0);
AT(sFriendData, m_unk_5, 0x5);
AT(sFriendData, m_unk_C, 0xC);
