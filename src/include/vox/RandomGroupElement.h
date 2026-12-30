#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x8 (never allocated alone)
struct RandomGroupElement {
    RandomGroupElement() : m_unk_0(0), m_unk_4(0) {}
    RandomGroupElement &operator=(const RandomGroupElement &other)
    {
        m_unk_0 = other.m_unk_0;
        m_unk_4 = other.m_unk_4;
        return *this;
    }

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(vox::RandomGroupElement, 0x8); // estimated
AT(vox::RandomGroupElement, m_unk_0, 0x0);
AT(vox::RandomGroupElement, m_unk_4, 0x4);
