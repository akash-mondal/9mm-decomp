#include "glitch/ps/PSConstants.h"
#include "game/CArmorManager.h"
#include <cstring>
#include <cstdio>
#include "game/CMemoryStream.h"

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
extern float g_00474fb0;

CArmorManager::CArmorManager()
    : m_isArmorDestroyed(false), m_armorAmount(0.0f)
{
    enum { TYPE_COUNT = 3 };

    m_unk_8[TYPE_COUNT] = 4;
    memset(m_unk_8, 0, TYPE_COUNT * sizeof(int));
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

float CArmorManager::DecreaseArmor(float damage)
{
    m_armorAmount -= damage;
    if (m_armorAmount <= g_00474fb0)
    {
        m_isArmorDestroyed = true;
        --m_unk_8[m_unk_8[3]];
        m_armorAmount = 0.0f;
        m_unk_8[3] = 4;
    }

    return m_armorAmount;
}

void CArmorManager::Reset()
{
    m_isArmorDestroyed = false;
    m_armorAmount = 0.0f;
    m_unk_8[3] = 4;
    m_unk_8[0] = 0;
    m_unk_8[1] = 0;
    m_unk_8[2] = 0;
}

void CArmorManager::Save(CMemoryStream &memoryStream)
{
    memoryStream.WriteData(m_unk_8, 0xc);
}

void CArmorManager::Load(CMemoryStream &memoryStream)
{
    memoryStream.ReadData(m_unk_8, 0xc);
}

int CArmorManager::GetArmorCount(int armorType) const
{
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xb1,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");

    return m_unk_8[armorType];
}

void CArmorManager::SetArmorCount(int armorType, int armorCount)
{
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xc4,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");

    m_unk_8[armorType] = armorCount;
}

float CArmorManager::GetArmorResistance(int armorType)
{
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xd5,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");

    return s_fArmorResistance[armorType];
}

float CArmorManager::GetArmorAmount() const
{
    return m_armorAmount;
}

int CArmorManager::GetActiveArmorType() const
{
    return m_unk_8[3];
}

bool CArmorManager::IsArmorActive() const
{
    return m_unk_8[3] != 4;
}

bool CArmorManager::IsArmorDestroyed() const
{
    return m_isArmorDestroyed;
}

void CArmorManager::DestroyArmor()
{
    m_isArmorDestroyed = true;
    --m_unk_8[m_unk_8[3]];
    m_armorAmount = 0.0f;
    m_unk_8[3] = 4;
}

void CArmorManager::DeactivateArmor()
{
    m_armorAmount = 0.0f;
    m_unk_8[3] = 4;
}

CArmorManager::~CArmorManager()
{
}
