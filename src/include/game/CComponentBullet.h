#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerSurface.h"

// size 0x40
struct CComponentBullet : IComponentBase {
    HEADER_INLINE virtual ~CComponentBullet() HEADER_EMPTY_BODY // slot +0x00 0x762ce

    HEADER_INLINE CComponentBullet(); // 0x75a4c
    HEADER_INLINE void Load(CMemoryStream *); // 0x760d0

    glitch::core::stringc m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    std::vector<CContainerSurface> m_unk_1C; // +0x1C
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
};
SIZE_IS(CComponentBullet, 0x40);
AT(CComponentBullet, m_unk_4, 0x4);
AT(CComponentBullet, m_unk_1C, 0x1C);
AT(CComponentBullet, m_unk_3C, 0x3C);
