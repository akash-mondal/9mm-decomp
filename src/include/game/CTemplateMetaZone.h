#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBase.h"
#include "game/CComponentMetaZone.h"

// size about 0x44 (never allocated alone)
struct CTemplateMetaZone : CComponentBase, CComponentMetaZone {
    HEADER_INLINE virtual ~CTemplateMetaZone() HEADER_EMPTY_BODY // slot +0x00 0x205c0

    HEADER_INLINE CTemplateMetaZone(); // 0x1cd9e
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e5f8

    glitch::core::stringc m_unk_40; // +0x40
};
SIZE_IS(CTemplateMetaZone, 0x44); // estimated
AT(CTemplateMetaZone, m_unk_40, 0x40);
