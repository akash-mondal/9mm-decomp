#include "game/CArmorManager.h"

#include <cstdio>

namespace Menus {
void OnArmorEquipped(int armor);
}

float CArmorManager::s_fArmorResistance[3];

static inline int GetActivationArmorCount(const CArmorManager &manager, int armorType)
{
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xb1,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");
    return manager.m_unk_8[armorType];
}

bool CArmorManager::ActivateSpecificArmor(int armorType, bool notify)
{
    m_isArmorDestroyed = false;
    if (armorType < 0 || armorType >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0x55,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");

    Menus::OnArmorEquipped(4);
    if (notify && GetActivationArmorCount(*this, armorType) <= 0)
        return false;

    m_unk_8[3] = armorType;
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xd5,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");
    m_armorAmount = s_fArmorResistance[armorType];
    if (notify)
        Menus::OnArmorEquipped(armorType);

    return true;
}

bool CArmorManager::ActivateArmor(bool notify)
{
    m_isArmorDestroyed = false;
    m_armorAmount = 0.0f;
    m_unk_8[3] = 4;

    bool activated = false;
    for (int armorType = 2; armorType >= 0 && activated != notify; --armorType)
        activated = ActivateSpecificArmor(armorType, true);

    return activated;
}

