#include "game/CWeaponManager.h"
#include "game/CBulletTime.h"
#include "game/CBulletsManager.h"
#include "game/CCollisionComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CTargetableComponent.h"
#include "game/CWeaponComponent.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/Capsule.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/PlayerComponent.h"
#include "game/TTarget.h"
#include "glitch/core/triangle3d.h"
#include "glitch/scene/ISceneNode.h"
#include <cmath>
#include <cstdio>

static inline void ResetTarget(TTarget &target)
{
    target.m_unk_0 = 0;
    target.m_unk_4 = 3.4028235e+38f;
    target.m_unk_8 = 0;
    target.m_unk_C = 0;
    target.m_unk_10 = 0;
    target.m_unk_14 = 0.0f;
    target.m_unk_18 = 0.0f;
    target.m_unk_1C = 0.0f;
    target.m_unk_38 = 1.0f;
    target.m_unk_3C = 1.0f;
    target.m_unk_44 = -1.0f;
    target.m_unk_48 = 0;
    target.m_collisionBody = 0;
}

void CWeaponManager::RestoreLoadedAmmoFromAllWeapons()
{
    for (int i = 0; i < static_cast<int>(m_unk_28.size()); ++i) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>(m_unk_28[i]->GetComponent(0x1e));
        int weaponType = weapon->m_componentWeapon->m_unk_48;
        if (!CGameProgress::Singleton[0]) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
        }
        CBulletsManager *bullets = CGameProgress::Singleton[0]->m_upgradesManager.m_bulletsManager;
        if (!bullets->HasExplosiveBullets(weaponType)) {
            int type = weapon->m_componentWeapon->m_unk_48;
            m_unk_0[type] = (m_unk_0[type] + weapon->m_ammo) - weapon->GetPremiumAmmo();
            int premiumAmmo = weapon->GetPremiumAmmo();
            int weaponId = weapon->GetWeaponID();
            if (!CGameProgress::Singleton[0]) {
                std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
            }
            CGameProgress::Singleton[0]->m_upgradesManager.m_bulletsManager->UsePremiumAmmoForWeapon(weaponId, -premiumAmmo);
            weapon->SetAmmo(0);
            weapon->SetPremiumAmmo(0);
        }
    }
}

bool CWeaponManager::AcquireTarget(
    glitch::core::line3df &line,
    TTarget &target,
    TTarget &secondaryTarget,
    float radius,
    CZone *zone)
{
    ResetTarget(target);
    ResetTarget(secondaryTarget);

    Capsule ray;
    ray.m_unk_0 = line.start.X;
    ray.m_unk_4 = line.start.Y;
    ray.m_unk_8 = line.start.Z;
    ray.m_unk_C = line.end;
    ray.m_unk_18 = radius;

    CLevel::GetLevel()->GetPlayerComponent();

    if (!MpManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    }

    bool hasTarget = false;
    if (MpManager::Singleton->IsMultiplayerGame()) {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        if (!MpManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        }
        int playerId = MpManager::Singleton->GetMpPlayer(player)->m_unk_18;
        CGameObject *ignoreObj = CLevel::GetLevel()->GetPlayer();
        if (CLevel::GetLevel()->GetTargetHitByRay(target, secondaryTarget, ray, ignoreObj, true, playerId)) {
            hasTarget = (target.m_unk_0 != 0);
        }
    } else {
        CGameObject *ignoreObj = CLevel::GetLevel()->GetPlayer();
        if (CLevel::GetLevel()->GetTargetHitByRay(target, secondaryTarget, ray, ignoreObj, true, 0)) {
            hasTarget = (target.m_unk_0 != 0);
        }
    }

    if (radius > 0.001f) {
        if (!hasTarget) {
            return false;
        }
        if (target.m_unk_0->m_targetableComponent->IsFriendly() ||
            target.m_unk_0->m_targetableComponent->IsNonHumanEnemy()) {
            ResetTarget(target);
            return false;
        }
    } else if (!hasTarget) {
        return false;
    }

    line.end = *reinterpret_cast<const glitch::core::vector3df *>(&target.m_unk_8);

    CCollisionComponent *col = static_cast<CCollisionComponent *>(target.m_unk_0->GetComponent(0xe));
    if (col) {
        if (col->m_unk_50) {
            col->m_unk_50 = false;
        } else {
            col = 0;
        }
    }

    glitch::core::vector3df hitPos(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df hitTri;
    ECollisionTypes colType = static_cast<ECollisionTypes>(0);
    if (CLevel::GetLevel()->CollisionCheck(line.start, zone, line.end, hitPos, hitTri, colType, true)) {
        float diffX = line.start.X - hitPos.X;
        float diffY = line.start.Y - hitPos.Y;
        float diffZ = line.start.Z - hitPos.Z;
        if (diffX * diffX + diffY * diffY + diffZ * diffZ < target.m_unk_4) {
            target.m_unk_0 = 0;
            line.end = hitPos;
        }
    }

    if (col) {
        col->m_unk_50 = true;
    }
    return true;
}

void CWeaponManager::ReloadCurrentWeapon(int amount)
{
    CWeaponComponent *weapon = 0;
    if (m_unk_34) {
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    }

    int weaponType = weapon->m_componentWeapon->m_unk_48;
    int needed = weapon->GetClipSize() - weapon->m_ammo;

    if (!CGameProgress::Singleton[0]) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    }
    CBulletsManager *bullets = CGameProgress::Singleton[0]->m_upgradesManager.m_bulletsManager;
    int explosiveCount = bullets->GetExplosiveBulletCount(weaponType);
    int premiumCount = bullets->GetPremiumAmmoCountForWeapon(GetCurrentWeaponID());

    m_unk_218 = false;

    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    if (CGameSettings::Singleton->m_unk_15) {
        if (!MpManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        }
        if (!MpManager::Singleton->IsMultiplayerGame()) {
            if (amount == 0) {
                amount = needed + weapon->m_ammo;
            }
            weapon->SetAmmo(amount);
            return;
        }
    }

    if (explosiveCount >= 1) {
        if (amount != 0 && amount + weapon->m_ammo <= weapon->GetClipSize()) {
            needed = amount;
        }
        CWeaponComponent *curWeapon = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
        if (explosiveCount - curWeapon->m_ammo < needed) {
            CWeaponComponent *curWeapon2 = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
            needed = explosiveCount - curWeapon2->m_ammo;
        }
        weapon->SetAmmo(needed + weapon->m_ammo);
    } else if (premiumCount >= 1) {
        if (amount != 0 && amount + weapon->m_ammo <= weapon->GetClipSize()) {
            needed = amount;
        }
        if (needed > 0) {
            if (needed <= premiumCount) {
                premiumCount = needed;
            }
            int remaining = (premiumCount - needed) + m_unk_0[weaponType];
            m_unk_0[weaponType] = remaining;
            int deficit = 0;
            if (remaining < 0) {
                deficit = -remaining;
                m_unk_0[weaponType] = 0;
            }
            weapon->SetAmmo((needed + weapon->m_ammo) - deficit);
            weapon->SetPremiumAmmo(premiumCount);
            bullets->UsePremiumAmmoForWeapon(GetCurrentWeaponID(), premiumCount);
        }
    } else {
        if (amount != 0 && amount + weapon->m_ammo <= weapon->GetClipSize()) {
            needed = amount;
        }
        int remaining = m_unk_0[weaponType] - needed;
        m_unk_0[weaponType] = remaining;
        int deficit = 0;
        if (remaining < 0) {
            deficit = -remaining;
            m_unk_0[weaponType] = 0;
        }
        weapon->SetAmmo((needed + weapon->m_ammo) - deficit);
    }
}

void CWeaponManager::GetAimRay(glitch::core::line3df &ray, CZone *&outZone)
{
    CWeaponComponent *weapon = 0;
    CGameObject *curObj = 0;
    if (m_unk_34) {
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
        curObj = m_unk_34;
    }

    float range = (weapon->m_componentWeapon->m_unk_4 == 5) ? 20000.0f : 10000.0f;

    CWeaponComponent *w = curObj ? static_cast<CWeaponComponent *>(curObj->GetComponent(0x1e)) : 0;
    glitch::scene::ISceneNode *node;
    if (w->m_unk_79 || !w->m_componentWeapon->m_unk_C || w->m_unk_7A) {
        node = w->m_unk_20;
    } else {
        node = w->m_unk_28;
    }

    ray.start = node->getAbsolutePosition();

    glitch::core::vector3df aimVec = CLevel::GetLevel()->GetPlayerComponent()->GetAimVector();
    ray.end.X = range * aimVec.X + ray.start.X;
    ray.end.Y = range * aimVec.Y + ray.start.Y;
    ray.end.Z = range * aimVec.Z + ray.start.Z;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    glitch::core::vector3df dir(
        ray.end.X - ray.start.X,
        ray.end.Y - ray.start.Y,
        ray.end.Z - ray.start.Z);
    dir.normalize();

    float playerRadius = player->GetRadius();
    float offX = ray.start.X - player->m_unk_58.X;
    float offY = ray.start.Y - player->m_unk_58.Y;
    float pullBack = (std::sqrt(offX * offX + offY * offY) - playerRadius) + 5.0f;
    if (pullBack < 0.0f) {
        pullBack = 0.0f;
    }

    float horizScale = 1.0f / std::sqrt(dir.X * dir.X + dir.Y * dir.Y);
    ray.start.X -= pullBack * dir.X * horizScale;
    ray.start.Y -= pullBack * dir.Y * horizScale;
    ray.start.Z -= pullBack * dir.Z * horizScale;

    CGameObject *player2 = CLevel::GetLevel()->GetPlayer();
    glitch::core::vector3df playerHead(
        player2->m_unk_58.X,
        player2->m_unk_58.Y,
        player2->m_unk_58.Z + 10.0f);
    outZone = player2->m_unk_CC->CheckChangedZone(playerHead, ray.start, 0);
}

void CWeaponManager::Shoot()
{
    if (m_unk_214) {
        return;
    }

    CWeaponComponent *weapon = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    if (!weapon->m_ammo) {
        return;
    }

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    CLevel::GetLevel()->GetPlayerComponent();

    glitch::core::line3df shotLine;
    shotLine.start = m_unk_A8.start;
    shotLine.end = m_unk_1C8;
    CZone *zone = m_unk_C0;

    if (!m_unk_4C.m_unk_0) {
        glitch::core::vector3df hitPos(0.0f, 0.0f, 0.0f);
        glitch::core::triangle3df hitTri;
        ECollisionTypes colType = static_cast<ECollisionTypes>(0);
        CZone *rootZone = CLevel::GetLevel()->GetZonesManager()->m_unk_0;
        if (CLevel::GetLevel()->CollisionCheck(m_unk_C4, rootZone, m_unk_D0, hitPos, hitTri, colType, true)) {
            shotLine.end = hitPos;
        }
    }

    CWeaponComponent *wRange = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    float range = (wRange->m_componentWeapon->m_unk_4 == 5) ? 20000.0f : 10000.0f;

    glitch::core::vector3df dir(
        shotLine.end.X - shotLine.start.X,
        shotLine.end.Y - shotLine.start.Y,
        shotLine.end.Z - shotLine.start.Z);
    dir.normalize();
    shotLine.end.X = shotLine.start.X + dir.X * range;
    shotLine.end.Y = shotLine.start.Y + dir.Y * range;
    shotLine.end.Z = shotLine.start.Z + dir.Z * range;

    CWeaponComponent *wOwner = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    wOwner->m_gameObject = player;

    CWeaponComponent *wShoot = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    wShoot->Shoot(shotLine, zone);

    if (!CBulletTime::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    bool bulletTimeActive = CBulletTime::Singleton->IsActive();
    CWeaponComponent *wRate = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    m_unk_21C = m_unk_21C % wRate->GetFireRate(bulletTimeActive);

    CWeaponComponent *wRecoil = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    m_unk_220 += wRecoil->m_componentWeapon->m_unk_38;
}
