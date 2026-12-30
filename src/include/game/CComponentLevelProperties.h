#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "glitch/video/SColor.h"
#include "game/CContainerAmbient.h"
#include "game/CContainerAmmo.h"
#include "game/CContainerGroup.h"
#include "game/CContainerSounds__.h"
#include "game/CContainerWeapon.h"
#include "game/CContainerWeaponVariation.h"

// size 0x7C
struct CComponentLevelProperties : IComponentBase {
    HEADER_INLINE virtual ~CComponentLevelProperties() HEADER_EMPTY_BODY // slot +0x00 0x2161e

    HEADER_INLINE CComponentLevelProperties(); // 0x1c50e
    HEADER_INLINE void Load(CMemoryStream *); // 0x21110

    int m_unk_4; // +0x4
    glitch::video::SColor m_color; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    glitch::core::stringc m_unk_1C; // +0x1C
    std::vector<CContainerSounds__> m_unk_20; // +0x20
    std::vector<CContainerAmbient> m_unk_2C; // +0x2C
    std::vector<CContainerWeapon> m_unk_38; // +0x38
    std::vector<CContainerAmmo> m_unk_44; // +0x44
    std::vector<CContainerWeaponVariation> m_unk_50; // +0x50
    std::vector<CContainerGroup> m_unk_5C; // +0x5C
    bool m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
};
SIZE_IS(CComponentLevelProperties, 0x7C);
AT(CComponentLevelProperties, m_unk_4, 0x4);
AT(CComponentLevelProperties, m_unk_38, 0x38);
AT(CComponentLevelProperties, m_unk_78, 0x78);
