#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerDestroySound.h"
#include "game/CContainerDestroyableObject.h"
#include "game/CContainerHitProperty.h"

// size 0x60
struct CComponentDestroyable : IComponentBase {
    HEADER_INLINE virtual ~CComponentDestroyable() HEADER_EMPTY_BODY // slot +0x00 0x98a64

    HEADER_INLINE CComponentDestroyable(); // 0x98132
    HEADER_INLINE void Load(CMemoryStream *); // 0x98dec

    int m_unk_4; // +0x4
    std::vector<CContainerDestroyableObject> m_unk_8; // +0x8
    bool m_unk_14; // +0x14
    glitch::core::stringc m_unk_18; // +0x18
    glitch::core::stringc m_unk_1C; // +0x1C
    std::vector<CContainerHitProperty> m_unk_20; // +0x20
    int m_unk_2C; // +0x2C
    glitch::core::stringc m_unk_30; // +0x30
    int m_unk_34; // +0x34
    glitch::core::stringc m_unk_38; // +0x38
    std::vector<CContainerDestroySound> m_unk_3C; // +0x3C
    glitch::core::stringc m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    bool m_unk_5C; // +0x5C
    bool m_unk_5D; // +0x5D
    bool m_unk_5E; // +0x5E
    bool m_unk_5F; // +0x5F
};
SIZE_IS(CComponentDestroyable, 0x60);
AT(CComponentDestroyable, m_unk_4, 0x4);
AT(CComponentDestroyable, m_unk_3C, 0x3C);
AT(CComponentDestroyable, m_unk_5F, 0x5F);

inline CComponentDestroyable::CComponentDestroyable()
{
}
