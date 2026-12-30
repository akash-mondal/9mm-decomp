#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x10
struct CComponentDoorAI : IComponentBase {
    HEADER_INLINE virtual ~CComponentDoorAI() HEADER_EMPTY_BODY // slot +0x00 0xf7c8c

    HEADER_INLINE CComponentDoorAI(); // 0xf5e24
    HEADER_INLINE void Load(CMemoryStream *); // 0xf62a8

    int m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
};
SIZE_IS(CComponentDoorAI, 0x10);
AT(CComponentDoorAI, m_unk_4, 0x4);
AT(CComponentDoorAI, m_unk_C, 0xC);
