#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct TWayPoint {

    CWayPointObject *m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
SIZE_IS(TWayPoint, 0xC);
AT(TWayPoint, m_unk_0, 0x0);
AT(TWayPoint, m_unk_8, 0x8);
