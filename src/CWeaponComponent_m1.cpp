#include "game/CWeaponComponent.h"
#include "game/Application.h"
#include "game/CBulletComponent.h"
#include "game/CBulletTime.h"
#include "game/CBulletsManager.h"
#include "game/CComponentWeapon.h"
#include "game/CContainerSounds_.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CTrophyManager.h"
#include "game/CZone.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/line3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

int getRand(int, int);
float getRand(float, float);

static CBulletTime *GetBulletTime()
{
    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 16,
               "../../src/Game/Gameplay/BulletTime.h");
    }
    return CBulletTime::Singleton;
}

static VoxSoundManager *GetVoxSoundManager()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

static CGameProgress *GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

static long long ReadSoundHandle(int low, int high)
{
    long long handle;
    unsigned int parts[2] = {
        static_cast<unsigned int>(low),
        static_cast<unsigned int>(high)
    };
    __builtin_memcpy(&handle, parts, sizeof(handle));
    return handle;
}

static void WriteSoundHandle(long long handle, int &low, int &high)
{
    unsigned int parts[2];
    __builtin_memcpy(parts, &handle, sizeof(handle));
    low = static_cast<int>(parts[0]);
    high = static_cast<int>(parts[1]);
}

void CWeaponComponent::PlayShootSound()
{
    if (m_componentWeapon->m_unk_80.empty()) {
        return;
    }

    OwnerIsRemotePlayer();

    bool isExterior = true;
    if (m_gameObject && m_gameObject->m_unk_CC) {
        isExterior = m_gameObject->m_unk_CC->IsExterior();
    }

    m_isShooting = true;

    if (!m_componentWeapon->m_unk_90.empty() && !m_componentWeapon->m_unk_94.empty()) {
        glitch::core::stringc soundName(m_componentWeapon->m_unk_80[0].m_unk_0);
        if (OwnerIsRemotePlayer()) {
            std::size_t pos = soundName.rfind("_st");
            if (pos != glitch::core::stringc::npos) {
                soundName.replace(pos, 3, "_m");
            }
        }

        long long handle = ReadSoundHandle(m_unk_7C, m_unk_80);
        if (handle != -1LL &&
            GetVoxSoundManager()->IsPlayingByHandleId(soundName.c_str(), handle)) {
            glitch::core::vector3df pos =
                IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
            GetVoxSoundManager()->SetSoundPositionByHandleId(
                soundName.c_str(), ReadSoundHandle(m_unk_7C, m_unk_80), pos);
            return;
        }

        glitch::core::vector3df pos =
            IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
        long long newHandle =
            GetVoxSoundManager()->Play(soundName.c_str(), pos, 0, false);
        WriteSoundHandle(newHandle, m_unk_7C, m_unk_80);
    } else {
        int index = getRand(0, static_cast<int>(m_componentWeapon->m_unk_80.size()) - 1);
        const glitch::core::stringc &chosen = isExterior
            ? m_componentWeapon->m_unk_80[index].m_unk_0
            : m_componentWeapon->m_unk_80[index].m_unk_4;

        glitch::core::stringc soundName(chosen);
        if (OwnerIsRemotePlayer()) {
            std::size_t pos = soundName.rfind("_st");
            if (pos != glitch::core::stringc::npos) {
                soundName.replace(pos, 3, "_m");
            }
        }

        glitch::core::vector3df pos =
            IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
        GetVoxSoundManager()->Play(soundName.c_str(), pos, 0, false);
    }
}

void CWeaponComponent::Init()
{
    ReInit();

    CGameObject *owner = IComponent::m_gameObject;
    m_unk_24 = owner->GetSceneNode()->getSceneNodeFromUID("shell-node");
    m_unk_20 = owner->GetSceneNode()->getSceneNodeFromUID("muzzle-node");

    if (m_componentWeapon->m_unk_4 == 5) {
        m_unk_30 = owner->GetSceneNode()->getSceneNodeFromUID("muzzle-node");
    }
    if (m_componentWeapon->m_unk_C) {
        m_unk_2C = m_unk_38->getSceneNodeFromUID("shell-node");
        m_unk_28 = m_unk_38->getSceneNodeFromUID("muzzle-node");
    }

    owner->SetVisible(false);
    m_unk_44.clear();

    m_unk_74 = 0;
    m_unk_70 = 0;
    m_unk_88 = 0;

    switch (owner->m_unk_7C) {
    case 0x236e:
        m_unk_70 = 100;
        break;
    case 0x2382:
        m_unk_70 = 110;
        break;
    case 0x2390:
        m_unk_70 = 162;
        break;
    case 0x23be:
        m_unk_70 = 76;
        break;
    case 0x23c0:
        m_unk_70 = 75;
        break;
    default:
        break;
    }

    m_unk_7A = false;
    StopPlayingShootSound(false);
    m_unk_84 = 0;
}

void CWeaponComponent::StopPlayingShootSound(bool force)
{
    if (!force && m_gameObject && m_gameObject->m_unk_175 && m_unk_70 > m_unk_74) {
        m_unk_78 = true;
        return;
    }

    glitch::core::stringc loopSound(m_componentWeapon->m_unk_80[0].m_unk_0);
    glitch::core::stringc stopSound;

    if (m_gameObject && m_gameObject->m_unk_CC) {
        stopSound = m_gameObject->m_unk_CC->IsExterior()
            ? m_componentWeapon->m_unk_90
            : m_componentWeapon->m_unk_94;
    }

    if (OwnerIsRemotePlayer()) {
        std::size_t pos = loopSound.rfind("_st");
        if (pos != glitch::core::stringc::npos) {
            loopSound.replace(pos, 3, "_m");
        }
        pos = stopSound.rfind("_st");
        if (pos != glitch::core::stringc::npos) {
            stopSound.replace(pos, 3, "_m");
        }
    }

    m_isShooting = false;
    long long handle = ReadSoundHandle(m_unk_7C, m_unk_80);
    if (GetVoxSoundManager()->IsPlayingByHandleId(loopSound.c_str(), handle)) {
        if (m_gameObject && m_gameObject->m_unk_CC) {
            m_unk_78 = false;
            glitch::core::vector3df pos =
                IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
            GetVoxSoundManager()->Play(stopSound.c_str(), pos, 0, false);
        }
        GetVoxSoundManager()->StopByHandleId(
            loopSound.c_str(), ReadSoundHandle(m_unk_7C, m_unk_80), 0);
        m_unk_7C = -1;
        m_unk_80 = -1;
    }
}

void CWeaponComponent::LaunchBullet(
    const glitch::core::vector3df &hitNormal,
    const glitch::core::triangle3df &/*hitTri*/,
    ECollisionTypes collisionType,
    const glitch::core::line3df &ray,
    int targetId,
    bool isExplosive,
    bool isPenetrating)
{
    CGameObject *bulletObj =
        CLevel::GetLevel()->GetElementById(m_componentWeapon->m_unk_4C, true, true);
    if (!bulletObj) {
        return;
    }

    bool shouldIncrement = false;
    if ((m_gameObject && m_gameObject->m_unk_175) || !Application::GetInstance()->m_unk_AF) {
        m_unk_88 = 0;
        shouldIncrement = true;
    } else {
        shouldIncrement = (m_unk_88 <= 0);
    }

    CBulletComponent *bullet =
        static_cast<CBulletComponent *>(bulletObj->GetComponent(0x1a));
    bullet->m_unk_78 = collisionType;

    float damage = getRand(m_componentWeapon->m_unk_10, m_componentWeapon->m_unk_14);
    int damageType = 15;
    if (isExplosive) {
        GetGameProgress();
        damage *= CBulletsManager::GetExplosiveDamageMultiplier(m_componentWeapon->m_unk_48);
        damageType = 3;
    }
    if (m_componentWeapon->m_unk_4 == 6) {
        damageType = 13;
    }

    glitch::core::vector3df zeroOffset(0.0f, 0.0f, 0.0f);
    bullet->Launch(
        ray.start,
        hitNormal,
        false,
        damageType,
        m_gameObject,
        zeroOffset,
        targetId,
        damage,
        true,
        IComponent::m_gameObject->m_unk_7C,
        isPenetrating);

    if (shouldIncrement) {
        ++m_unk_88;
    } else {
        m_unk_88 = 0;
    }

    if (CLevel::GetLevel()->GetPlayer() == m_gameObject) {
        GetGameProgress()->m_trophyManager.OnFirePerPellet();
    }
}

void CWeaponComponent::PlayMuzzleEffect()
{
    if (m_componentWeapon->m_unk_4 == 5 && CLevel::GetLevel()->m_unk_71) {
        return;
    }

    if (Application::GetInstance()->m_unk_AF && m_unk_84 >= 2) {
        m_unk_84 = 0;
        return;
    }

    int effectId = GetBulletTime()->IsActive()
        ? m_componentWeapon->m_unk_70
        : m_componentWeapon->m_unk_6C;

    CGameObject *effectObj = CLevel::GetLevel()->GetElementById(effectId, true, false);
    if (!effectObj) {
        return;
    }

    glitch::scene::ISceneNode *muzzleNode =
        (m_unk_79 || !m_componentWeapon->m_unk_C || m_unk_7A)
            ? m_unk_20
            : m_unk_28;

    muzzleNode->addChild(effectObj->GetSceneNode());

    CEffectComponent *effect =
        static_cast<CEffectComponent *>(effectObj->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
    ++m_unk_84;
}
