#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBase.h"

// size about 0x40 (never allocated alone)
struct CTemplateZone : CComponentBase {
    HEADER_INLINE virtual ~CTemplateZone() HEADER_EMPTY_BODY // slot +0x00 0x20614

    HEADER_INLINE CTemplateZone(); // 0x1c4c6
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e63a

    glitch::core::stringc m_unk_30; // +0x30
    glitch::core::stringc m_unk_34; // +0x34
    float m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
    char pad_3D[3]; // +0x3D
};
SIZE_IS(CTemplateZone, 0x40); // estimated
AT(CTemplateZone, m_unk_30, 0x30);
AT(CTemplateZone, m_unk_3C, 0x3C);
