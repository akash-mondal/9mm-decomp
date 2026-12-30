#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct CCollisionZone {
    void RemoveCollisionObject(CCollisionComponent *); // 0x7d65c

    __gnu_cxx::__normal_iterator<CCollisionComponent **, std::vector<CCollisionComponent *> > m_unk_0; // +0x0
    __gnu_cxx::__normal_iterator<CCollisionComponent **, std::vector<CCollisionComponent *> > m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(CCollisionZone, 0x10); // estimated
AT(CCollisionZone, m_unk_0, 0x0);
AT(CCollisionZone, m_unk_C, 0xC);
