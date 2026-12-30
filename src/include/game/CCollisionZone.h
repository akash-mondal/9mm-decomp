#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct CCollisionZone {
    CCollisionZone(CZone *zone) : m_unk_C(zone) {} // inlined in the original
    void AddCollisionObject(CCollisionComponent *component) { m_unk_0.push_back(component); } // inlined in the original
    void RemoveCollisionObject(CCollisionComponent *); // 0x7d65c

    std::vector<CCollisionComponent *> m_unk_0; // +0x0
    CZone *m_unk_C; // +0xC
};
SIZE_IS(CCollisionZone, 0x10); // estimated
AT(CCollisionZone, m_unk_0, 0x0);
AT(CCollisionZone, m_unk_C, 0xC);
