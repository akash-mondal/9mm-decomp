#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x20
struct CComponentRollingBarrel : IComponentBase {
    HEADER_INLINE virtual ~CComponentRollingBarrel() HEADER_EMPTY_BODY // slot +0x00 0xf85be

    HEADER_INLINE CComponentRollingBarrel(); // 0xf5ebc
    HEADER_INLINE void Load(CMemoryStream *); // 0xf6208

    glitch::core::stringc m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
SIZE_IS(CComponentRollingBarrel, 0x20);
AT(CComponentRollingBarrel, m_unk_4, 0x4);
AT(CComponentRollingBarrel, m_unk_10, 0x10);
AT(CComponentRollingBarrel, m_unk_1C, 0x1C);

inline CComponentRollingBarrel::CComponentRollingBarrel()
{
}
