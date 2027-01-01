#include "game/CBulletsManager.h"

#include <stdio.h>

void CBulletsManager::UseExplosiveBullet(int bulletCategory)
{
    int countIndex;

    if ((unsigned)bulletCategory > 9)
    {
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp");
        countIndex = 4;
    }
    else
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

bool CBulletsManager::HasExplosiveBullets(int bulletCategory)
{
    int countIndex;

    if ((unsigned)bulletCategory > 9)
    {
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp");
        countIndex = 4;
    }
    else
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
    }

    return this->m_unk_0[countIndex] > 0;
}

int CBulletsManager::GetExplosiveBulletCount(int bulletCategory)
{
    int countIndex;

    if ((unsigned)bulletCategory > 9)
    {
        printf("assert %s failed(%d) %s\n",
               "eBulletCategory >= 0 && eBulletCategory < k_BulletCategory_Count",
               0xb5,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/BulletsManager.cpp");
        countIndex = 4;
    }
    else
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
    default:
        countIndex = 4;
        break;
    }
    return this->m_unk_0[countIndex];
}
