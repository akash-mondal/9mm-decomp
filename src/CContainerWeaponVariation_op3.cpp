#include "game/CContainerPrimaryWeapon.h"
#include "game/CContainerSecondaryWeapon.h"
#include "game/CContainerWeaponVariation.h"

CContainerWeaponVariation &CContainerWeaponVariation::operator=(const CContainerWeaponVariation &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_C = other.m_unk_C;
    return *this;
}
