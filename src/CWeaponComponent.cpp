#include "glitch/ps/PSConstants.h"
#include "game/CWeaponComponent.h"
#include "game/Application.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CComponentWeapon.h"
#include "game/CLevel.h"
#include "glitch/scene/ISceneNode.h"
#include "game/CBulletComponent.h"
#include "game/CBulletTime.h"
#include "game/CBulletsManager.h"
#include "game/CContainerSounds_.h"
#include "game/CGameProgress.h"
#include "game/CTrophyManager.h"
#include "game/CZone.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/line3d.h"
#include "glitch/core/vector3d.h"
#include "game/CUpgradesManager.h"
#include "game/CMemoryStream.h"
#include "game/MpManager.h"
#include <cstdio>
#include "game/CGameSettings.h"
#include "game/CMotionComponent.h"
#include "game/CWeaponManager.h"
#include "game/PlayerComponent.h"
#include "glitch/core/triangle3d.h"


float getRand(float, float);

static inline bool BothNonEmpty(const glitch::core::stringc &first, const glitch::core::stringc &second)
{
    return !first.empty() && !second.empty();
}

static inline bool UseDefaultShell(const CWeaponComponent *component)
{
    return component->m_unk_79 || !component->m_componentWeapon->m_unk_C || component->m_unk_7A;
}

void CWeaponComponent::ResetComponent()
{
    Init();
}

void CWeaponComponent::SetVisible(bool visible)
{
    if (m_unk_34)
        m_unk_34->setVisible(visible);
    if (m_unk_38 && !m_unk_7A)
        m_unk_38->setVisible(visible);
}

void CWeaponComponent::ShowLeftWeapon(bool show)
{
    m_unk_7A = !show;
    if (m_unk_38)
        m_unk_38->setVisible(show);
}

int CWeaponComponent::GetWeaponID() const
{
    return IComponent::m_gameObject->m_unk_7C;
}

int CWeaponComponent::GetFireRate(bool premium) const
{
    if (premium)
        return m_componentWeapon->m_unk_1C;
    return m_componentWeapon->m_unk_18;
}

void CWeaponComponent::SetPremiumAmmo(int ammo)
{
    m_premiumAmmo = ammo;
}

int CWeaponComponent::GetPremiumAmmo() const
{
    return m_premiumAmmo;
}

void CWeaponComponent::SetAmmo(int ammo)
{
    m_ammo = ammo;
}

bool CWeaponComponent::ShootSoundLoops() const
{
    return BothNonEmpty(m_componentWeapon->m_unk_90, m_componentWeapon->m_unk_94);
}

bool CWeaponComponent::IsShooting() const
{
    return m_isShooting;
}

bool CWeaponComponent::IsShotgun() const
{
    return !m_componentWeapon->m_unk_8C.empty() || IComponent::m_gameObject->m_unk_7C == 0x2391;
}

void CWeaponComponent::PlayShellEffect()
{
    if (Application::GetInstance()->m_unk_AF && m_gameObject && m_gameObject->m_unk_F0)
        return;

    CGameObject *effectObject = CLevel::GetLevel()->GetElementById(m_componentWeapon->m_unk_74, true, false);
    if (!effectObject)
        return;

    if (UseDefaultShell(this))
        m_unk_24->addChild(effectObject->GetSceneNode());
    else
        m_unk_2C->addChild(effectObject->GetSceneNode());

    CEffectComponent *effect = static_cast<CEffectComponent *>(effectObject->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
    return;
}

float CWeaponComponent::GetWeaponDamage()
{
    return getRand(m_componentWeapon->m_unk_10, m_componentWeapon->m_unk_14);
}

bool CWeaponComponent::IsBenelli() const
{
    return IComponent::m_gameObject->m_unk_7C == 0x2391;
}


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

        if (m_unk_7C != -1LL &&
            GetVoxSoundManager()->IsPlayingByHandleId(soundName.c_str(), m_unk_7C)) {
            GetVoxSoundManager()->SetSoundPositionByHandleId(
                soundName.c_str(), m_unk_7C,
                IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition());
        } else {
            glitch::core::vector3df pos =
                IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
            m_unk_7C = GetVoxSoundManager()->Play(soundName.c_str(), pos, 0, false);
        }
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

        GetVoxSoundManager()->Play(soundName.c_str(),
            IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition(), 0, false);
    }
}

void CWeaponComponent::Init()
{
    ReInit();

    m_unk_24 = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("shell-node");
    m_unk_20 = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("muzzle-node");

    if (m_componentWeapon->m_unk_4 == 5) {
        m_unk_30 = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("muzzle-node");
    }
    if (m_componentWeapon->m_unk_C) {
        m_unk_2C = m_unk_38->getSceneNodeFromUID("shell-node");
        m_unk_28 = m_unk_38->getSceneNodeFromUID("muzzle-node");
    }

    IComponent::m_gameObject->SetVisible(false);
    m_unk_44.clear();

    m_unk_74 = 0;
    m_unk_70 = 0;
    const int id = IComponent::m_gameObject->m_unk_7C;
    m_unk_88 = 0;

    switch (id) {
    case 0x23c0:
        m_unk_70 = 75;
        break;
    case 0x2390:
        m_unk_70 = 162;
        break;
    case 0x23be:
        m_unk_70 = 76;
        break;
    case 0x236e:
        m_unk_70 = 100;
        break;
    case 0x2382:
        m_unk_70 = 110;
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
    if (!force && m_gameObject && m_gameObject->m_unk_175 && m_unk_74 < m_unk_70) {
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
    long long handle = m_unk_7C;
    if (GetVoxSoundManager()->IsPlayingByHandleId(loopSound.c_str(), handle)) {
        if (m_gameObject && m_gameObject->m_unk_CC) {
            m_unk_78 = false;
            glitch::core::vector3df pos =
                IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
            GetVoxSoundManager()->Play(stopSound.c_str(), pos, 0, false);
        }
        GetVoxSoundManager()->StopByHandleId(
            loopSound.c_str(), m_unk_7C, 0);
        m_unk_7C = -1;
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
    const bool explosive = isExplosive;
    const bool penetrating = isPenetrating;
    CGameObject *bulletObj =
        CLevel::GetLevel()->GetElementById(m_componentWeapon->m_unk_4C, true, true);
    if (!bulletObj) {
        return;
    }

    const int count = m_unk_88;
    bool shouldIncrement = false;
    const int counter = m_unk_88;
    if (m_gameObject && m_gameObject->m_unk_175) {
        m_unk_88 = 0;
        shouldIncrement = true;
    } else if (Application::GetInstance()->m_unk_AF) {
        shouldIncrement = (counter <= 0);
    } else {
        m_unk_88 = 0;
        shouldIncrement = true;
    }

    CBulletComponent *bullet =
        static_cast<CBulletComponent *>(bulletObj->GetComponent(0x1a));
    bullet->m_unk_78 = collisionType;

    float damage = getRand(m_componentWeapon->m_unk_10, m_componentWeapon->m_unk_14);
    int damageType = 15;
    if (explosive) {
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
        penetrating);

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

    const bool useFirst = m_unk_79 || !m_componentWeapon->m_unk_C || m_unk_7A;
    if (useFirst) {
        m_unk_20->addChild(effectObj->GetSceneNode());
    } else {
        m_unk_28->addChild(effectObj->GetSceneNode());
    }

    CEffectComponent *effect =
        static_cast<CEffectComponent *>(effectObj->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
    ++m_unk_84;
}


glitch::scene::ISceneNode *ConstructColladaScene(const char *);
template <>
std::deque<int>::~deque() ;

template <>
std::_Deque_base<int, std::allocator<int> >::_Deque_base(
    const std::allocator<int> &, std::size_t) ;

void CWeaponComponent::Enable(bool enable)
{
    m_unk_D = enable;
}

int CWeaponComponent::GetType() const
{
    return 0x1e;
}

void CWeaponComponent::PlayReloadSound()
{
    m_isShooting = false;
    glitch::core::stringc sound = m_componentWeapon->m_unk_7C;
    if (OwnerIsRemotePlayer()) {
        glitch::core::stringc::size_type position = sound.rfind("_st");
        if (position != glitch::core::stringc::npos)
            sound.replace(position, 3, "_m");
    }
    glitch::core::vector3df position = IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
    VoxSoundManager::GetInstance()->Play(sound.c_str(), position, 0, false);
}

void CWeaponComponent::PlayNoAmmoSound()
{
    m_isShooting = false;
    glitch::core::stringc sound = m_componentWeapon->m_unk_78;
    if (OwnerIsRemotePlayer()) {
        glitch::core::stringc::size_type position = sound.rfind("_st");
        if (position != glitch::core::stringc::npos)
            sound.replace(position, 3, "_m");
    }
    glitch::core::vector3df position = IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
    VoxSoundManager::GetInstance()->Play(sound.c_str(), position, 0, false);
}

void CWeaponComponent::PlayPumpSound()
{
    glitch::core::stringc sound = m_componentWeapon->m_unk_8C;
    if (OwnerIsRemotePlayer()) {
        glitch::core::stringc::size_type position = sound.rfind("_st");
        if (position != glitch::core::stringc::npos)
            sound.replace(position, 3, "_m");
    }
    glitch::core::vector3df position = IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
    VoxSoundManager::GetInstance()->Play(sound.c_str(), position, 0, false);
}

void CWeaponComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentWeapon = new CComponentWeapon();
        m_componentWeapon->Load(stream);
    } else {
        m_componentWeapon = static_cast<CComponentWeapon *>(IComponent::m_unk_8);
    }
    m_unk_34 = IComponent::m_gameObject->GetSceneNode();
    if (m_componentWeapon->m_unk_C) {
        m_unk_38 = ConstructColladaScene(IComponent::m_gameObject->m_unk_88.c_str());
    }
    if (m_componentWeapon == 0)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 100,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Weapons/WeaponComponent.cpp");
    StopPlayingShootSound(false);
    m_isShooting = false;
}

void CWeaponComponent::ReInit()
{
    m_isShooting = false;
    StopPlayingShootSound(false);
    m_unk_84 = 0;
}

CWeaponComponent::CWeaponComponent(CGameObject *gameObject)
    : IComponent(gameObject),
      m_ammo(0),
      m_premiumAmmo(0),
      m_unk_18(false),
      m_componentWeapon(0),
      m_unk_20(0),
      m_unk_24(0),
      m_unk_28(0),
      m_unk_2C(0),
      m_unk_30(0),
      m_unk_34(0),
      m_unk_38(0),
      m_gameObject(0),
      m_unk_44()
{
    m_isShooting = false;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_79 = true;
    m_unk_7A = false;
    m_unk_7C = -1;
    m_unk_84 = 0;
    m_unk_88 = 0;
}

int CWeaponComponent::GetClipSize() const
{
    int weaponType = m_componentWeapon->m_unk_48;
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
               "../../src/GameProgress.h");
    if (CGameProgress::Singleton[0]->m_upgradesManager.IsXMagUnlocked(weaponType))
        return m_componentWeapon->m_unk_58 * 2;
    return m_componentWeapon->m_unk_58;
}

bool CWeaponComponent::OwnerIsRemotePlayer() const
{
    bool result = false;
    if (m_gameObject != 0) {
        if (m_gameObject->GetComponent(0x22) != 0)
            result = true;
        else if (MpManager::GetInstance() != 0) {
            if (MpManager::Singleton->IsMultiplayerGame()) {
                if (m_gameObject->m_unk_175 == 0)
                    result = true;
            }
        }
    }
    return result;
}

CWeaponComponent::~CWeaponComponent()
{
    if (m_componentWeapon != 0 && m_componentWeapon != m_unk_8) {
        delete m_componentWeapon;
        m_componentWeapon = 0;
    }
    if (m_unk_38 != 0) {
        m_unk_38->remove();
        m_unk_38->drop();
    }
}


// m_unk_44 holds the time left until each ejected shell hits the ground, oldest first.
struct WeaponDequeAccess : std::deque<int> {
    using std::deque<int>::_M_impl;
};

void CWeaponComponent::Update(int deltaTime)
{
    if (!OwnerIsRemotePlayer()) {
        typedef std::_Deque_iterator<int, int &, int *> DequeIter;
        WeaponDequeAccess &d = reinterpret_cast<WeaponDequeAccess &>(m_unk_44);
        DequeIter &start = d._M_impl._M_start;
        DequeIter &finish = d._M_impl._M_finish;
        for (int i = 0; i != finish - start; ++i)
            start[i] -= deltaTime;

        if (!m_unk_44.empty() && m_unk_44[0] < 0) {
            const glitch::core::vector3df position = static_cast<IComponent *>(this)->m_gameObject->GetSceneNode()->getAbsolutePosition();
            if (VoxSoundManager::Singleton == NULL)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->PlayEvent("env_bullet_shells", position, 0);
            m_unk_44.pop_front();
        }
    }

    m_unk_74 += deltaTime;
    if (m_unk_78)
        StopPlayingShootSound(false);
}

// CWeaponComponent_h1.cpp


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
