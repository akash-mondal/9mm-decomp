#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct channel {
    channel(); // 0x1fc2d0
    channel(const channel &); // 0x1fc974
    ~channel(); // 0x20f728
    void read(const slim::XmlNode *); // 0x1fc044
    channel &operator=(const channel &); // 0x1fccc6

    std::string m_unk_0; // +0x0
    std::string m_unk_4; // +0x4
    std::string m_unk_8; // +0x8
    std::vector<item> m_unk_C; // +0xC
};
SIZE_IS(channel, 0x18);
AT(channel, m_unk_0, 0x0);
AT(channel, m_unk_C, 0xC);
