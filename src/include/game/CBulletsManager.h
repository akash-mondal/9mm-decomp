#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x3C
struct CBulletsManager {
    ~CBulletsManager(); // 0x1a2e46
    CBulletsManager(); // 0x1a30c2
    void SetRegularBullets(int, int); // 0x1a2e4c
    static float GetExplosiveDamageMultiplier(int); // 0x1a2e5e
    static int WeaponIdToCategory(int); // 0x1a2e6a
    static int ExternalToInternalBulletCategory(int); // 0x1a2ee6
    void SetExplosiveBulletCount(int, int); // 0x1a2f42
    int GetExplosiveBulletCountInternal(int); // 0x1a2f84
    int GetPremiumAmmoCount(int); // 0x1a2fc4
    void Load(CMemoryStream &); // 0x1a3004
    void Save(CMemoryStream &); // 0x1a304a
    void Reset(); // 0x1a3090
    int GetPremiumAmmoCountForWeapon(int); // 0x1a30cc
    void UsePremiumAmmoForWeapon(int, int); // 0x1a314c
    int GetExplosiveBulletCount(int); // 0x1a31d0
    bool HasExplosiveBullets(int); // 0x1a3232
    void UseExplosiveBullet(int); // 0x1a329c

    int m_unk_0[15]; // +0x0
};
SIZE_IS(CBulletsManager, 0x3C);
AT(CBulletsManager, m_unk_0, 0x0);
