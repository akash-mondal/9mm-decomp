#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x14
struct CComponentMesh : IComponentBase {
    HEADER_INLINE virtual ~CComponentMesh() HEADER_EMPTY_BODY // slot +0x00 0xf1afe

    HEADER_INLINE CComponentMesh(); // 0xf08d2
    HEADER_INLINE CComponentMesh(const CComponentMesh &); // 0xf1a68
    HEADER_INLINE void Load(CMemoryStream *); // 0xf0b78

    glitch::core::stringc m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    bool m_unk_9; // +0x9
    bool m_unk_A; // +0xA
    bool m_unk_B; // +0xB
    bool m_unk_C; // +0xC
    glitch::core::stringc m_unk_10; // +0x10
};
SIZE_IS(CComponentMesh, 0x14);
AT(CComponentMesh, m_unk_4, 0x4);
AT(CComponentMesh, m_unk_A, 0xA);
AT(CComponentMesh, m_unk_10, 0x10);
