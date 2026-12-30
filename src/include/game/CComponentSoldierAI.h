#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerRelations.h"

// size 0x6C
struct CComponentSoldierAI : IComponentBase {
    HEADER_INLINE virtual ~CComponentSoldierAI() HEADER_EMPTY_BODY // slot +0x00 0xe0dd0

    HEADER_INLINE CComponentSoldierAI(); // 0xe0074
    HEADER_INLINE void Load(CMemoryStream *); // 0xe05c6

    glitch::core::stringc m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    bool m_unk_9; // +0x9
    int m_unk_C; // +0xC
    float m_unk_10; // +0x10
    int m_unk_14; // +0x14
    glitch::core::stringc m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    glitch::core::stringc m_unk_24; // +0x24
    bool m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    bool m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    std::vector<CContainerRelations> m_unk_40; // +0x40
    glitch::core::stringc m_unk_4C; // +0x4C
    glitch::core::stringc m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    bool m_unk_68; // +0x68
};
SIZE_IS(CComponentSoldierAI, 0x6C);
AT(CComponentSoldierAI, m_unk_4, 0x4);
AT(CComponentSoldierAI, m_unk_30, 0x30);
AT(CComponentSoldierAI, m_unk_68, 0x68);
