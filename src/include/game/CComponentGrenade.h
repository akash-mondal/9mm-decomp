#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerGrenadeSound.h"

// size 0x34
struct CComponentGrenade : IComponentBase {
    HEADER_INLINE virtual ~CComponentGrenade() HEADER_EMPTY_BODY // slot +0x00 0xf7c32

    HEADER_INLINE CComponentGrenade(); // 0xf5e46
    HEADER_INLINE void Load(CMemoryStream *); // 0xf8ed4

    int m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    bool m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    glitch::core::stringc m_unk_20; // +0x20
    glitch::core::stringc m_unk_24; // +0x24
    std::vector<CContainerGrenadeSound> m_unk_28; // +0x28
};
SIZE_IS(CComponentGrenade, 0x34);
AT(CComponentGrenade, m_unk_4, 0x4);
AT(CComponentGrenade, m_unk_18, 0x18);
AT(CComponentGrenade, m_unk_28, 0x28);
