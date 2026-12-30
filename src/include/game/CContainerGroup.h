#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct CContainerGroup {
    CContainerGroup(); // 0x1c494
    ~CContainerGroup(); // 0x1ce64
    CContainerGroup(const CContainerGroup &); // 0x1f0ea
    void Load(CMemoryStream *); // 0x1e0ee
    CContainerGroup &operator=(const CContainerGroup &); // 0x1f020

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    std::vector<CContainerMetaZone> m_unk_C; // +0xC
};
SIZE_IS(CContainerGroup, 0x18);
AT(CContainerGroup, m_unk_0, 0x0);
AT(CContainerGroup, m_unk_C, 0xC);
