#include "game/CArmorManager.h"
#include "game/CMemoryStream.h"

#include <cstdio>

extern float g_00474fb0;

CArmorManager::~CArmorManager()
{
}

void CArmorManager::DeactivateArmor()
{
    m_armorAmount = 0.0f;
    m_unk_8[3] = 4;
}

void CArmorManager::DestroyArmor()
{
    m_isArmorDestroyed = true;
    --m_unk_8[m_unk_8[3]];
    m_armorAmount = 0.0f;
    m_unk_8[3] = 4;
}

bool CArmorManager::IsArmorDestroyed() const
{
    return m_isArmorDestroyed;
}

bool CArmorManager::IsArmorActive() const
{
    return m_unk_8[3] != 4;
}

int CArmorManager::GetActiveArmorType() const
{
    return m_unk_8[3];
}

float CArmorManager::GetArmorAmount() const
{
    return m_armorAmount;
}

float CArmorManager::GetArmorResistance(int armorType)
{
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xd5,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");

    return s_fArmorResistance[armorType];
}

void CArmorManager::SetArmorCount(int armorType, int armorCount)
{
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xc4,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");

    m_unk_8[armorType] = armorCount;
}

int CArmorManager::GetArmorCount(int armorType) const
{
    if (static_cast<unsigned int>(armorType) >= 3)
        printf("assert %s failed(%d) %s\n", "eArmorType >= 0 && eArmorType < E_ARMOR_TYPE_COUNT", 0xb1,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/ArmorManager.cpp");

    return m_unk_8[armorType];
}

void CArmorManager::Load(CMemoryStream &memoryStream)
{
    memoryStream.ReadData(m_unk_8, 0xc);
}

void CArmorManager::Save(CMemoryStream &memoryStream)
{
    memoryStream.WriteData(m_unk_8, 0xc);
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
