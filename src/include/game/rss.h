#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x8 (never allocated alone)
struct rss {
    void read(const slim::XmlNode *); // 0x1fc1d8

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(rss, 0x8); // estimated
AT(rss, m_unk_0, 0x0);
AT(rss, m_unk_4, 0x4);
