#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerSounds.h"

// size 0x4C
struct CComponentProjectile : IComponentBase {
    HEADER_INLINE virtual ~CComponentProjectile() HEADER_EMPTY_BODY // slot +0x00 0xda838

    HEADER_INLINE CComponentProjectile() throw(); // 0xda73e
    HEADER_INLINE void Load(CMemoryStream *); // 0xdac14

    bool m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::core::stringc m_unk_1C; // +0x1C
    glitch::core::stringc m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    glitch::core::stringc m_unk_2C; // +0x2C
    std::vector<CContainerSounds> m_unk_30; // +0x30
    bool m_unk_3C; // +0x3C
    glitch::core::stringc m_unk_40; // +0x40
    glitch::core::stringc m_unk_44; // +0x44
    float m_unk_48; // +0x48
};
SIZE_IS(CComponentProjectile, 0x4C);
AT(CComponentProjectile, m_unk_4, 0x4);
AT(CComponentProjectile, m_unk_24, 0x24);
AT(CComponentProjectile, m_unk_48, 0x48);
