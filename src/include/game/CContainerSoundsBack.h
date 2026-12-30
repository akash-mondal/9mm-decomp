#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerSoundsBack {
    CContainerSoundsBack(); // 0xf5dd2
    CContainerSoundsBack(const CContainerSoundsBack &); // 0xf7dba
    ~CContainerSoundsBack(); // 0xf7e12
    void Load(CMemoryStream *); // 0xf61a0
    CContainerSoundsBack &operator=(const CContainerSoundsBack &); // 0xf68aa

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
};
SIZE_IS(CContainerSoundsBack, 0x8);
AT(CContainerSoundsBack, m_unk_0, 0x0);
AT(CContainerSoundsBack, m_unk_4, 0x4);
