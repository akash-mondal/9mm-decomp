#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct TCoverObject {
    bool operator<(const TCoverObject &other) const { return m_unk_4 < other.m_unk_4; }

    CCoverPoint *m_unk_0; // +0x0
    float m_unk_4; // +0x4
};
SIZE_IS(TCoverObject, 0x8);
AT(TCoverObject, m_unk_0, 0x0);
AT(TCoverObject, m_unk_4, 0x4);
