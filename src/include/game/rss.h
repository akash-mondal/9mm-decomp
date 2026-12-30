#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x8 (never allocated alone)
struct rss {
    void read(const slim::XmlNode *); // 0x1fc1d8

    std::vector<channel> m_channels; // +0x0
};
SIZE_IS(rss, 0xC); // estimated
