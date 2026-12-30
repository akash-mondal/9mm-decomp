#include "game/CBulletsManager.h"

#include <stdio.h>

int CBulletsManager::GetExplosiveBulletCount(int bulletCategory)
{
    switch (bulletCategory)
    {
    case 1:
    case 2:
        return this->m_unk_0[0];
    case 3:
    case 4:
    case 5:
    case 6:
        return this->m_unk_0[2];
    case 7:
        return this->m_unk_0[1];
    case 9:
        return this->m_unk_0[3];
    case 0:
    case 8:
        return this->m_unk_0[4];
    default:
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp");
        return this->m_unk_0[4];
    }
}

bool CBulletsManager::HasExplosiveBullets(int bulletCategory)
{
    switch (bulletCategory)
    {
    case 1:
    case 2:
        return this->m_unk_0[0] > 0;
    case 3:
    case 4:
    case 5:
    case 6:
        return this->m_unk_0[2] > 0;
    case 7:
        return this->m_unk_0[1] > 0;
    case 9:
        return this->m_unk_0[3] > 0;
    case 0:
    case 8:
        return this->m_unk_0[4] > 0;
    default:
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp");
        return this->m_unk_0[4] > 0;
    }
}

void CBulletsManager::UseExplosiveBullet(int bulletCategory)
{
    int countIndex;

    switch (bulletCategory)
    {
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
    case 0:
    case 8:
        countIndex = 4;
        break;
    default:
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp");
        countIndex = 4;
        break;
    }

    if (this->m_unk_0[countIndex] <= 0)
    {
        printf("assert %s failed(%d) %s\n",
               "m_nExplosiveBulletCount[eBulletCategory] > 0",
               0x77,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp");
    }

    --this->m_unk_0[countIndex];
}
