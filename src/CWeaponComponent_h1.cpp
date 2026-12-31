// CWeaponComponent_h1.cpp
#include "game/CWeaponComponent.h"
#include "game/CBulletsManager.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CMotionComponent.h"
#include "game/CWeaponManager.h"
#include "game/MpManager.h"
#include "game/PlayerComponent.h"
#include "glitch/core/line3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"

extern int random(int, int);
extern float getRand(float, float);

namespace {

const int WEAPON_TYPE_5 = 5;
const int PLAYER_STATE_9 = 9;
const int RECOIL_TIME = 500;

}

void CWeaponComponent::Shoot(const glitch::core::line3df &line, CZone *zone)
{
    if (CLevel::GetLevel()->GetPlayer() == m_gameObject) {
        if (CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(
                m_componentWeapon->m_unk_48))
            CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->UseExplosiveBullet(
                m_componentWeapon->m_unk_48);
        else if (m_premiumAmmo > 0)
            --m_premiumAmmo;
        CGameProgress::GetInstance()->m_trophyManager.OnFire();
    }

    for (int pellet = 0; pellet != m_componentWeapon->m_unk_44; ++pellet) {
        bool fixedSpread = m_componentWeapon->m_unk_4 == WEAPON_TYPE_5 && !CLevel::GetLevel()->m_unk_71;
        glitch::core::line3df shot(line);

        if (fixedSpread || random(0, 100) >= m_componentWeapon->m_unk_50) {
            float angle = getRand(-m_componentWeapon->m_unk_54, m_componentWeapon->m_unk_54);
            if (fixedSpread)
                angle = 8.0f;

            glitch::core::vector3df direction = line.start - line.end;
            float radius = sin(glitch::core::degToRad(angle)) * std::sqrt(direction.getLengthSQ());
            glitch::core::vector3df offset(getRand(-1.0f, 1.0f), getRand(-1.0f, 1.0f),
                                            getRand(-1.0f, 1.0f));
            offset.normalize();
            offset *= radius;
            shot.end += offset;
        }

        glitch::core::vector3df hitPosition;
        glitch::core::triangle3df hitTriangle;
        ECollisionTypes collisionType;
        CLevel::GetLevel()->CollisionCheck(shot.start, zone, shot.end, hitPosition, hitTriangle, collisionType, true);

        bool explosive = CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(
            m_componentWeapon->m_unk_48);
        LaunchBullet(hitPosition, hitTriangle, collisionType, shot, 0, explosive, pellet <= 0);

        // The other players see a single shot, even for a weapon with several pellets.
        if (MpManager::GetInstance()->IsMultiplayerGame() && pellet == 0) {
            if (m_componentWeapon->m_unk_44 > 1)
                MpManager::GetInstance()->MP_AddLaunchBulletMessage(line.start, line.end, explosive, collisionType,
                                                                  m_gameObject);
            else
                MpManager::GetInstance()->MP_AddLaunchBulletMessage(line.start, hitPosition, explosive, collisionType,
                                                                  m_gameObject);
        }
    }

    CMotionComponent *motion = m_gameObject->m_motionComponent;
    if (motion && motion->IsOneHandAiming())
        m_unk_79 = true;
    else
        m_unk_79 = !m_unk_79;

    PlayShellEffect();
    PlayMuzzleEffect();
    PlayShootSound();
    m_unk_74 = 0;

    if (!m_gameObject->m_unk_175 || CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != PLAYER_STATE_9) {
        --m_ammo;
    } else if (!CGameSettings::GetInstance()->m_unk_15 || MpManager::GetInstance()->IsMultiplayerGame()) {
        int ammo = CLevel::GetLevel()->m_weaponManager->GetNotLoadedAmmo(m_componentWeapon->m_unk_48);
        CLevel::GetLevel()->m_weaponManager->SetNotLoadedAmmo(ammo - 1);
    }

    int recoilTime = RECOIL_TIME;
    m_unk_44.push_back(recoilTime);
}
