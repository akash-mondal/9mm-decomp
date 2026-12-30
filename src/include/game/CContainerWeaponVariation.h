#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct CContainerWeaponVariation {
    CContainerWeaponVariation(); // 0x1c462
    ~CContainerWeaponVariation(); // 0x1ceb8
    CContainerWeaponVariation(const CContainerWeaponVariation &); // 0x1ec1c
    void Load(CMemoryStream *); // 0x1e1f4
    CContainerWeaponVariation &operator=(const CContainerWeaponVariation &); // 0x1f3be

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    std::vector<CContainerSecondaryWeapon> m_unk_C; // +0xC
};
SIZE_IS(CContainerWeaponVariation, 0x18);
AT(CContainerWeaponVariation, m_unk_0, 0x0);
AT(CContainerWeaponVariation, m_unk_C, 0xC);
