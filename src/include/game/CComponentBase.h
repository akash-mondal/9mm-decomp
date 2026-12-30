#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "glitch/core/vector3d.h"

// size 0x30
struct CComponentBase : IComponentBase {
    HEADER_INLINE virtual ~CComponentBase() HEADER_EMPTY_BODY // slot +0x00 0x1cd8a

    CComponentBase() : m_unk_8(0.0f, 0.0f, 0.0f), m_unk_14(0.0f, 0.0f, 0.0f), m_unk_20(0.0f, 0.0f, 0.0f) {}
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e50e

    int m_unk_4; // +0x4
    glitch::core::vector3df m_unk_8; // +0x8
    glitch::core::vector3df m_unk_14; // +0x14
    glitch::core::vector3df m_unk_20; // +0x20
    bool m_unk_2C; // +0x2C
    bool m_unk_2D; // +0x2D
    bool m_unk_2E; // +0x2E
    bool m_unk_2F; // +0x2F
};
SIZE_IS(CComponentBase, 0x30);
AT(CComponentBase, m_unk_4, 0x4);
AT(CComponentBase, m_unk_2C, 0x2C);
AT(CComponentBase, m_unk_2F, 0x2F);
