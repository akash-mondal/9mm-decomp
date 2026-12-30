#include "game/CBulletsManager.h"
#include "game/CMemoryStream.h"

#include <stdio.h>

namespace
{
const char kSourceFile[] = "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp";
}

CBulletsManager::~CBulletsManager()
{
}

void CBulletsManager::SetRegularBullets(int category, int count)
{
    m_unk_0[category + 5] = count;
}

float CBulletsManager::GetExplosiveDamageMultiplier(int)
{
    return 3.0f;
}

int CBulletsManager::WeaponIdToCategory(int weaponId)
{
    switch (weaponId)
    {
    case 0x13a1:
    case 0x238f:
    case 0x23c3:
    case 0x23c4:
        return 2;
    case 0x2382:
    case 0x23c1:
        return 6;
    case 0x23a0:
        return 9;
    case 0x23a1:
        return 8;
    case 0x23bb:
    case 0x23bd:
        return 4;
    default:
        return 0;
    }
}

int CBulletsManager::ExternalToInternalBulletCategory(int bulletCategory)
{
    switch (bulletCategory)
    {
    case 0:
    case 8:
        return 4;
    case 1:
    case 2:
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
        return 2;
    case 7:
        return 1;
    case 9:
        return 3;
    default:
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               kSourceFile);
        return 4;
    }
}

void CBulletsManager::SetExplosiveBulletCount(int category, int count)
{
    if (static_cast<unsigned int>(category) >= 4)
    {
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < E_EXPLOSIVE_BULLET_GRENADES",
               0x9d,
               kSourceFile);
    }
    m_unk_0[category] = count;
}

int CBulletsManager::GetExplosiveBulletCountInternal(int category)
{
    if (static_cast<unsigned int>(category) >= 4)
    {
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < E_EXPLOSIVE_BULLET_GRENADES",
               0x93,
               kSourceFile);
    }
    return m_unk_0[category];
}

int CBulletsManager::GetPremiumAmmoCount(int category)
{
    if (static_cast<unsigned int>(category) >= 10)
    {
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0x56,
               kSourceFile);
    }
    return m_unk_0[category + 5];
}

void CBulletsManager::Load(CMemoryStream& stream)
{
    stream.ReadData(this, 0x10);
    stream.ReadData(&m_unk_0[5], 0x28);
}

void CBulletsManager::Save(CMemoryStream& stream)
{
    stream.WriteData(this, 0x10);
    stream.WriteData(&m_unk_0[5], 0x28);
}

CBulletsManager::CBulletsManager()
{
    void (CBulletsManager::*volatile reset)() = &CBulletsManager::Reset;
    (this->*reset)();
}

void CBulletsManager::Reset()
{
    m_unk_0[0] = 0;
    m_unk_0[1] = 0;
    m_unk_0[2] = 0;
    m_unk_0[3] = 0;
    m_unk_0[5] = 0;
    m_unk_0[6] = 0;
    m_unk_0[7] = 0;
    m_unk_0[8] = 0;
    m_unk_0[9] = 0;
    m_unk_0[10] = 0;
    m_unk_0[11] = 0;
    m_unk_0[12] = 0;
    m_unk_0[13] = 0;
    m_unk_0[14] = 0;
}

int CBulletsManager::GetPremiumAmmoCountForWeapon(int weaponId)
{
    return m_unk_0[WeaponIdToCategory(weaponId) + 5];
}

void CBulletsManager::UsePremiumAmmoForWeapon(int weaponId, int count)
{
    m_unk_0[WeaponIdToCategory(weaponId) + 5] -= count;
}
