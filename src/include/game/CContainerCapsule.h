#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x30
struct CContainerCapsule {
    HEADER_INLINE void Load(CMemoryStream *); // 0xe50de

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    glitch::core::vector3df m_unk_8; // +0x8
    glitch::core::vector3df m_unk_14; // +0x14
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    glitch::core::stringc m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
};
SIZE_IS(CContainerCapsule, 0x30);
AT(CContainerCapsule, m_unk_0, 0x0);
AT(CContainerCapsule, m_unk_14, 0x14);
AT(CContainerCapsule, m_unk_2C, 0x2C);
