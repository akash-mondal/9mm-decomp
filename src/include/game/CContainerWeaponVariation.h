#pragma once
#include "std.h"
#include "fwd.h"
#include "game/CContainerPrimaryWeapon.h"
#include "game/CContainerSecondaryWeapon.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct CContainerWeaponVariation {
    HEADER_INLINE CContainerWeaponVariation(); // 0x1c462
    HEADER_INLINE ~CContainerWeaponVariation() throw() HEADER_EMPTY_BODY // 0x1ceb8
    HEADER_INLINE CContainerWeaponVariation(const CContainerWeaponVariation &); // 0x1ec1c
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e1f4
    HEADER_INLINE CContainerWeaponVariation &operator=(const CContainerWeaponVariation &); // 0x1f3be

    std::vector<CContainerPrimaryWeapon> m_unk_0; // +0x0
    std::vector<CContainerSecondaryWeapon> m_unk_C; // +0xC
};
SIZE_IS(CContainerWeaponVariation, 0x18);
AT(CContainerWeaponVariation, m_unk_0, 0x0);
AT(CContainerWeaponVariation, m_unk_C, 0xC);

inline CContainerWeaponVariation::CContainerWeaponVariation()
{
}
