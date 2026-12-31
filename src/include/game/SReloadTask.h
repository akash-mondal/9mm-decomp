#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct SReloadTask {
    SReloadTask(int type, CZone *zone) : m_unk_0(type), m_zone(zone) {}

    int m_unk_0; // +0x0
    CZone *m_zone; // +0x4
};
SIZE_IS(SReloadTask, 0x8);
AT(SReloadTask, m_unk_0, 0x0);
AT(SReloadTask, m_zone, 0x4);
