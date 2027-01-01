#include "glitch/ps/PSConstants.h"
#include "game/CBulletsManager.h"
#include "game/CMemoryStream.h"

#include <stdio.h>

namespace
{
const char kSourceFile[] = "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp";
}

void CBulletsManager::UsePremiumAmmoForWeapon(int weaponId, int count)
{
    m_unk_0[WeaponIdToCategory(weaponId) + 5] -= count;
}

int CBulletsManager::GetPremiumAmmoCountForWeapon(int weaponId)
{
    return m_unk_0[WeaponIdToCategory(weaponId) + 5];
}

void CBulletsManager::Reset()
{
    m_unk_0[0] = 0;
    m_unk_0[1] = 0;
    m_unk_0[2] = 0;
    m_unk_0[3] = 0;
    memset(&m_unk_0[5], 0, 0x28);
}

void CBulletsManager::Save(CMemoryStream& stream)
{
    stream.WriteData(this, 0x10);
    stream.WriteData(&m_unk_0[5], 0x28);
}

void CBulletsManager::Load(CMemoryStream& stream)
{
    stream.ReadData(this, 0x10);
    stream.ReadData(&m_unk_0[5], 0x28);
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

int CBulletsManager::ExternalToInternalBulletCategory(int bulletCategory)
{
    int countIndex;

    if ((unsigned)bulletCategory > 9)
    {
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               kSourceFile);
    }
    switch (bulletCategory)
    {
    case 0:
    case 8:
        countIndex = 4;
        break;
    case 1:
    case 2:
        countIndex = 0;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        countIndex = 2;
        break;
    case 7:
        countIndex = 1;
        break;
    case 9:
        countIndex = 3;
        break;
    default:
        countIndex = 4;
        break;
    }
    return countIndex;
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
    case 0x23bb:
    case 0x23bd:
        return 4;
    case 0x2382:
    case 0x23c1:
        return 6;
    case 0x23a0:
        return 9;
    case 0x23a1:
        return 8;
    default:
        return 0;
    }
}

float CBulletsManager::GetExplosiveDamageMultiplier(int)
{
    return 3.0f;
}

void CBulletsManager::SetRegularBullets(int category, int count)
{
    m_unk_0[category + 5] = count;
}

CBulletsManager::~CBulletsManager()
{
}
