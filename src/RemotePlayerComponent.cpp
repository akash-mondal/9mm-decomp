#include "game/CZone.h"
#include "glitch/ps/PSConstants.h"
#include "game/RemotePlayerComponent.h"
#include "game/CBulletTime.h"
#include "game/CComponentRemotePlayerComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CGameSettings.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CSpawnPointObject.h"
#include "game/CTargetableComponent.h"
#include "game/CWeaponComponent.h"
#include "game/CZonesManager.h"
#include "game/EnemySoundsManager.h"
#include "game/MaterialEvents.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/PlayerPosition.h"
#include "game/VoxSoundManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

int S_GetTime();
int getRand(int, int);
int random(int);
int random(int, int);
const std::string &GetFootstepSoundEvent(int material, bool running);

extern const char *SHOOT_ANIM_NAMES[88];
extern const char *HURT_ANIM_NAMES[28];
extern const char *SHOTGUN_RELOAD_ANIM_NAMES[4];

namespace {

extern const char *const MP_DEATH_ANIMS[] = {
    "mc_death_front", "mc_pistol_zw_hit_chest_die", "mc_ak47_instant_death2", "mc_pistol_zw_hit_chest_spin_l_die",
    "mc_m16_stand_multihit_die", "mc_m16_stand_multihit_die1", "mc_pistol_death1", "mc_pistol_death2", "mc_pistol_death3",
    "mc_pistol_death4", "mc_pistol_death5", "mc_pistol_zw_hit_head_die_02", "mc_pistol_instant_death2"
};

const int MAX_POSITIONS = 64;

enum PlayerStateFlags
{
    STATE_CROUCHED_MOVE = 1,
    STATE_SPRINT = 2,
    STATE_CROUCH = 4,
    STATE_ROLL = 8,
    STATE_RUN = 16,
    STATE_SHOOT = 32,
    STATE_BULLET_TIME = 64
};

}

static inline int GetReloadTime(CWeaponComponent *weapon, bool bulletTime)
{
    return bulletTime ? weapon->m_componentWeapon->m_unk_24 : weapon->m_componentWeapon->m_unk_20;
}

static inline float GetRunSpeedFactor(CWeaponComponent *weapon, bool bulletTime)
{
    return bulletTime ? weapon->m_componentWeapon->m_unk_2C : weapon->m_componentWeapon->m_unk_28;
}

static inline int GetVoice(CLevel *level, int index)
{
    return level->m_unk_E0[index];
}

static inline float NormalizeAngle(float angle)
{
    while (angle >= 180.0f)
        angle -= 360.0f;
    while (angle < -180.0f)
        angle += 360.0f;
    return angle;
}

int RemotePlayerComponent::GetType() const
{
    return 0x22;
}

void RemotePlayerComponent::ResetComponent()
{
    ReInit();
}

void RemotePlayerComponent::Enable(bool)
{
}

void RemotePlayerComponent::onEvent(const IEvent *, const EventManager *)
{
}

CWeaponComponent *RemotePlayerComponent::GetWeaponComponent()
{
    return m_weaponComponent;
}

float RemotePlayerComponent::GetHeight() const
{
    if (m_unk_71)
        return 110.0f;
    return 180.0f;
}

void RemotePlayerComponent::AttachWeaponNode()
{
    CWeaponComponent *weapon = m_weaponComponent;
    if (!weapon)
        return;

    if (m_unk_24) {
        m_unk_24->addChild(weapon->m_unk_34);
        weapon = m_weaponComponent;
        if (!weapon)
            return;
    }

    if (!m_unk_28)
        return;
    if (!weapon->m_componentWeapon->m_unk_C)
        return;

    m_unk_28->addChild(weapon->m_unk_38);
}

bool RemotePlayerComponent::IsInvulnerable()
{
    return m_unk_34 > 0;
}

void RemotePlayerComponent::UpdateMoveIntensity(glitch::core::vector2df move)
{
    if (move != glitch::core::vector2df(0.0f, 0.0f)) {
        float sum = __builtin_fabsf(move.X) + __builtin_fabsf(move.Y);
        move.X /= sum;
        move.Y /= sum;
        if (move.Y >= 0.0f) {
            m_unk_50 = move.Y;
            m_unk_54 = 0.0f;
            m_unk_40 = move.X < 0.0f ? -move.X : 0.0f;
            m_unk_44 = move.X >= 0.0f ? move.X : 0.0f;
            m_unk_48 = 0.0f;
            m_unk_4C = 0.0f;
            if (move.Y > __builtin_fabsf(move.X))
                m_unk_3C = 1;
            else
                m_unk_3C = move.X < 0.0f ? 0 : 2;
        } else {
            m_unk_50 = 0.0f;
            m_unk_54 = -move.Y;
            m_unk_40 = 0.0f;
            m_unk_44 = 0.0f;
            m_unk_48 = move.X < 0.0f ? -move.X : 0.0f;
            m_unk_4C = move.X >= 0.0f ? move.X : 0.0f;
            if (-move.Y > __builtin_fabsf(move.X))
                m_unk_3C = 1;
            else
                m_unk_3C = move.X < 0.0f ? 0 : 2;
        }
    } else {
        m_unk_50 = 0.0f;
        m_unk_54 = 0.0f;
        m_unk_40 = 0.0f;
        m_unk_44 = 0.0f;
        m_unk_48 = 0.0f;
        m_unk_4C = 0.0f;
        m_unk_3C = 1;
    }
    m_unk_3C = 1;
}

int RemotePlayerComponent::GetCurrentWeaponId()
{
    if (m_weaponComponent)
        return m_weaponComponent->GetWeaponID();
    return 0;
}

void RemotePlayerComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        CComponentRemotePlayerComponent *component =
            new CComponentRemotePlayerComponent();
        m_componentRemotePlayerComponent = component;
        component->Load(stream);
    } else {
        m_componentRemotePlayerComponent =
            static_cast<CComponentRemotePlayerComponent *>(IComponent::m_unk_8);
    }

    if (m_componentRemotePlayerComponent == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x8a,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/RemotePlayerComponent.cpp");
    }
}

void RemotePlayerComponent::Shoot()
{
    if (IComponent::m_gameObject->IsDead())
        return;

    m_weaponComponent->m_gameObject = IComponent::m_gameObject;
    m_weaponComponent->m_unk_79 ^= true;
    m_weaponComponent->PlayShootSound();
    m_weaponComponent->PlayMuzzleEffect();
    m_weaponComponent->PlayShellEffect();
    m_unk_34 = 0;
}

void RemotePlayerComponent::ChangeWeapon()
{
    m_playerAnimationComponent->TorsoAnimStart("mc_weapon_change", false, 1.0f, 300);
    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
}

void RemotePlayerComponent::ReInit()
{
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0.0f;
    m_unk_44 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = 0.0f;
    m_unk_50 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_5C = 0.0f;
    m_unk_60 = 0.0f;
    m_unk_64 = 0.0f;
    m_unk_68 = 0.0f;
    m_unk_6F = false;
    m_unk_70 = false;
    m_unk_71 = false;
    m_unk_72 = false;
    m_unk_73 = false;
    m_unk_74 = false;
    m_unk_6D = false;
    m_unk_6E = false;

    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
}

void RemotePlayerComponent::SpawnPlayer()
{
    int spawnPointRoom = m_unk_30;
    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }

    CSpawnPointObject *spawnPoint =
        CLevel::GetLevel()->FindSpawnPointInRooms(spawnPointRoom);
    if (spawnPoint) {
        IComponent::m_gameObject->SetPosition(spawnPoint->m_unk_58);
        IComponent::m_gameObject->SetRotation(spawnPoint->m_unk_64);
        IComponent::m_gameObject->SetZone(spawnPoint->m_unk_CC);

        CZone *zone = spawnPoint->m_unk_CC;
        CZonesManager::GetInstance()->TeleportInZone(zone);
        m_unk_34 = 3000;
        return;
    }

    if (!IComponent::m_gameObject->m_unk_CC) {
        printf("assert %s failed(%d) %s\n", "m_pObject->GetZone()", 0x260,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/RemotePlayerComponent.cpp");
    }
}

void RemotePlayerComponent::SwapWeapon(int weaponId)
{
    if (m_gameObject) {
        m_gameObject->SetVisible(false);
        if (m_weaponComponent) {
            m_weaponComponent->StopPlayingShootSound(true);
            m_weaponComponent = 0;
        }
        if (m_gameObject) {
            delete m_gameObject;
            m_gameObject = 0;
        }
    }

    m_gameObject = CLevel::GetLevel()->m_gameObjectManager->CreateObjectFromLibrary(weaponId, 0, 0);
    m_weaponComponent = static_cast<CWeaponComponent *>(m_gameObject->GetComponent(0x1e));
    if (m_weaponComponent) {
        m_weaponComponent->Init();
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }

    AttachWeaponNode();
    m_gameObject->SetVisible(true);
    if (m_weaponComponent->m_componentWeapon->m_unk_4 == 5) {
        m_gameObject->SetRotation(glitch::core::vector3df(0.0f, 0.0f, 0.0f));
    }
    m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(
        m_weaponComponent->m_componentWeapon->m_unk_8);
}

void RemotePlayerComponent::UpdateRollIntensity(glitch::core::vector2df roll)
{
    if (roll.X != 0.0f || roll.Y != 0.0f) {
        float sum = __builtin_fabsf(roll.X) + __builtin_fabsf(roll.Y);
        roll.X /= sum;
        roll.Y /= sum;
        m_unk_60 = roll.Y >= 0.0f ? roll.Y : 0.0f;
        m_unk_64 = roll.Y < 0.0f ? -roll.Y : 0.0f;
        m_unk_58 = roll.X < 0.0f ? -roll.X : 0.0f;
        m_unk_5C = roll.X >= 0.0f ? roll.X : 0.0f;
    } else {
        m_unk_60 = 0.0f;
        m_unk_64 = 0.0f;
        m_unk_58 = 0.0f;
        m_unk_5C = 0.0f;
    }
}

RemotePlayerComponent::~RemotePlayerComponent()
{
    if (m_gameObject) {
        delete m_gameObject;
        m_gameObject = 0;
    }
}

bool RemotePlayerComponent::MoveTo(const glitch::core::vector3df &position)
{
    glitch::core::vector3df movement = position - IComponent::m_gameObject->GetPosition();
    m_unk_AC.smooth(movement, S_GetTime(), 0.9f, 250);

    glitch::core::vector2df direction(m_unk_AC.m_value.X, m_unk_AC.m_value.Y);
    direction.rotateBy(-IComponent::m_gameObject->m_unk_64.Z);
    direction.normalize();

    float forward = direction.dotProduct(glitch::core::vector2df(0.0f, 1.0f));
    if (__builtin_fabsf(forward) < 0.2f)
        direction.Y = m_unk_E0 * __builtin_fabsf(direction.Y);
    else
        m_unk_E0 = direction.Y > 0.0f ? 1.0f : -1.0f;

    UpdateMoveIntensity(direction);
    IComponent::m_gameObject->SetPosition(position);
    return true;
}

void RemotePlayerComponent::ReloadWeapon()
{
    m_unk_6D = true;
    m_playerAnimationComponent->TorsoAnimStart(SHOOT_ANIM_NAMES[m_weaponComponent->m_componentWeapon->m_unk_8 * 6 + 2], false, 1.0f, 300);
    float duration = m_playerAnimationComponent->GetReloadingAnimDuration();
    int reloadTime = GetReloadTime(m_weaponComponent, CBulletTime::GetInstance()->IsActive());
    m_playerAnimationComponent->SetReloadingAnimScale(duration / reloadTime);

    if (m_weaponComponent) {
        m_weaponComponent->PlayReloadSound();
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
}

RemotePlayerComponent::RemotePlayerComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_unk_14(0)
    , m_gameObject(NULL)
    , m_weaponComponent(NULL)
    , m_unk_24(NULL)
    , m_unk_28(NULL)
    , m_playerAnimationComponent(NULL)
    , m_unk_30(0)
    , m_unk_34(0)
    , m_unk_38(0)
    , m_unk_3C(0)
    , m_unk_40(0.0f)
    , m_unk_44(0.0f)
    , m_unk_48(0.0f)
    , m_unk_4C(0.0f)
    , m_unk_50(0.0f)
    , m_unk_54(0.0f)
    , m_unk_58(0.0f)
    , m_unk_5C(0.0f)
    , m_unk_60(0.0f)
    , m_unk_64(0.0f)
    , m_unk_68(0.0f)
    , m_unk_6D(false)
    , m_unk_6E(false)
    , m_unk_6F(false)
    , m_unk_70(false)
    , m_unk_71(false)
    , m_unk_72(false)
    , m_unk_73(false)
    , m_unk_74(false)
    , m_unk_75(false)
    , m_unk_78(0)
    , m_unk_AC()
    , m_unk_E0(1.0f)
{
    IComponent::m_gameObject->m_componentListenerArray.AddComponent(this);
    IComponent::m_gameObject->m_healthComponent->m_unk_38.AddComponent(this);
    static_cast<IComponent *>(this)->ReInit();
}

void RemotePlayerComponent::Init()
{
    SpawnPlayer();

    m_playerAnimationComponent = IComponent::m_gameObject->m_playerAnimationComponent;
    m_playerAnimationComponent->m_unk_108.AddComponent(this);
    m_playerAnimationComponent->SetMoveIntensities(
        &m_unk_40, &m_unk_44, &m_unk_48, &m_unk_4C, &m_unk_50, &m_unk_54);
    m_playerAnimationComponent->SetRollIntensities(
        &m_unk_58, &m_unk_5C, &m_unk_60, &m_unk_64);
    m_playerAnimationComponent->SetupCustomEvents();

    m_unk_24 = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop1-node");
    m_unk_28 = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop2-node");

    if (m_unk_24)
        m_unk_24->getParent()->getUID();

    if (!m_gameObject) {
        m_gameObject = CLevel::GetLevel()->m_gameObjectManager->CreateObjectFromLibrary(
            0x235d, NULL, NULL);
        m_gameObject->SetVisible(true);
        m_weaponComponent = static_cast<CWeaponComponent *>(m_gameObject->GetComponent(0x1e));
        if (m_weaponComponent) {
            m_weaponComponent->Init();
            m_weaponComponent->m_gameObject = IComponent::m_gameObject;
            m_weaponComponent->StopPlayingShootSound(true);
        }
        AttachWeaponNode();
    }

    m_unk_78 = random(20000, 30000);
}

void RemotePlayerComponent::PlayBodyRollSound()
{
    glitch::core::vector3df start = IComponent::m_gameObject->GetPosition();
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    ECollisionTypes material;
    CLevel::GetLevel()->CollisionCheck(glitch::core::vector3df(start), IComponent::m_gameObject->m_unk_CC, start + glitch::core::vector3df(0.0f, 0.0f, -50.0f), hit, triangle, material, true);
    IComponent::m_gameObject->m_unk_44 = material;

    for (int i = 0; i != 19; ++i) {
        if (MATERIAL_JUMP_EVENTS[i].first == material) {
            char sound[64];
            snprintf(sound, sizeof(sound), "%s_mp", MATERIAL_JUMP_EVENTS[i].second.second.c_str());
            VoxSoundManager::GetInstance()->Play(sound, start, 0, false);
        }
    }
}

void RemotePlayerComponent::PlayJumpStartSound()
{
    int material = IComponent::m_gameObject->m_unk_44;
    for (int i = 0; i != 19; ++i) {
        int eventMaterial = MATERIAL_JUMP_EVENTS[i].first;
        if (material == eventMaterial) {
            char sound[64];
            snprintf(sound, sizeof(sound), "%s_mp", MATERIAL_JUMP_EVENTS[i].second.first.c_str());
            VoxSoundManager::GetInstance()->Play(sound, IComponent::m_gameObject->GetPosition(), 0, false);
        }
    }
}

void RemotePlayerComponent::StartJumpShoot(glitch::core::vector2df &direction)
{
    m_unk_70 = true;
    m_playerAnimationComponent->StateAnimStop(400);
    m_playerAnimationComponent->StateAnimStart(18, 1.0f, 400);

    float angle = NormalizeAngle(static_cast<float>(atan2(-direction.X, -direction.Y) * glitch::core::RADTODEG) + IComponent::m_gameObject->m_unk_64.Z);
    m_unk_68 = angle;
    glitch::core::vector2df roll(0.0f, 1.0f);
    roll.rotateBy(angle);
    UpdateRollIntensity(roll.normalize());
    PlayJumpStartSound();
}

void RemotePlayerComponent::PlayFootstepSound()
{
    glitch::core::vector3df start = IComponent::m_gameObject->GetPosition();
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    ECollisionTypes material;
    CLevel::GetLevel()->CollisionCheck(glitch::core::vector3df(start), IComponent::m_gameObject->m_unk_CC, start + glitch::core::vector3df(0.0f, 0.0f, -40.0f), hit, triangle, material, true);
    IComponent::m_gameObject->m_unk_44 = material;

    char sound[64];
    snprintf(sound, sizeof(sound), "%s_mp", GetFootstepSoundEvent(material, m_unk_73).c_str());
    VoxSoundManager::GetInstance()->PlayEvent(sound, start, 0);
}

void RemotePlayerComponent::OnEvent(int event, const void *data)
{
    switch (event) {
    case 10:
        if (m_weaponComponent) {
            m_weaponComponent->m_gameObject = IComponent::m_gameObject;
            m_weaponComponent->StopPlayingShootSound(true);
        }
        ReceiveDamage(*static_cast<const CDamage *>(data));
        break;
    case 7:
        ReceiveDamage(*static_cast<const CDamage *>(data));
        break;
    case 5: {
        const char *name = *static_cast<const char *const *>(data);
        if (strcmp(name, "SPECIAL_JUMP_HIT_GROUND") == 0) {
            VoxSoundManager::GetInstance()->Play("sfx_body_roll_concrete_mp", IComponent::m_gameObject->GetPosition(), 0, false);
        } else if (strcmp(name, "MC_BODY_ROLL") == 0) {
            PlayBodyRollSound();
        } else if (strcmp(name, "SHOTGUN_FIRE_END") == 0) {
            if (!m_unk_75 && !m_playerAnimationComponent->TorsoAnimRunning()) {
                m_unk_6E = !m_weaponComponent->IsBenelli();
                m_playerAnimationComponent->TorsoAnimStart(SHOTGUN_RELOAD_ANIM_NAMES[m_unk_3C], false, 1.0f, 300);
                int rate = m_weaponComponent->GetFireRate(CBulletTime::GetInstance()->IsActive());
                m_playerAnimationComponent->SetReloadingAnimScale((m_playerAnimationComponent->GetShootingAnimDuration() + 1000.0f) / rate);
                m_weaponComponent->PlayPumpSound();
            }
        } else if (strcmp(name, "RELOAD_END") == 0) {
            if (m_unk_6D && m_weaponComponent->IsShotgun() && !m_weaponComponent->IsBenelli() && !m_unk_75) {
                m_playerAnimationComponent->TorsoAnimStop(30);
                m_playerAnimationComponent->TorsoAnimStart("mc_remington_aim_reload_end", false, 1.0f, 100);
            }
        } else if (strcmp(name, "MC_SND_STEP") == 0) {
            PlayFootstepSound();
        }
        break;
    }
    }
}

void RemotePlayerComponent::UpdateRandomTalkSounds(int deltaTime)
{
    if (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_1C)
        return;
    if (m_unk_78 < deltaTime) {
        if (!IComponent::m_gameObject->m_unk_13C || CLevel::GetLevel()->GetPlayer() == IComponent::m_gameObject)
            return;

        if (MpManager::GetInstance()->IsTeamGame()) {
            int localPlayer = CLevel::GetLevel()->GetPlayerComponent()->m_unk_170;
            MpManager *manager = MpManager::GetInstance();
            if (manager->m_unk_4510[localPlayer]->m_unk_18 == 1) {
                if (manager->m_unk_4510[m_unk_14]->m_unk_18 == 1) {
                    if (random(3) == 0)
                        EnemySoundsManager::GetInstance()->PlaySupportSound(GetVoice(CLevel::GetLevel(), m_unk_7C), IComponent::m_gameObject->GetPosition());
                } else {
                    EnemySoundsManager::GetInstance()->PlayTalkSound(GetVoice(CLevel::GetLevel(), m_unk_7C), IComponent::m_gameObject->GetPosition(), m_unk_14, 0, false);
                }
            } else if (manager->m_unk_4510[m_unk_14]->m_unk_18 == 1) {
                EnemySoundsManager::GetInstance()->PlayTalkSound(GetVoice(CLevel::GetLevel(), m_unk_7C), IComponent::m_gameObject->GetPosition(), m_unk_14, 0, false);
            }
        } else {
            EnemySoundsManager::GetInstance()->PlayTalkSound(GetVoice(CLevel::GetLevel(), m_unk_7C), IComponent::m_gameObject->GetPosition(), m_unk_14, 0, false);
        }
        m_unk_78 = random(20000, 30000);
    } else {
        m_unk_78 -= deltaTime;
    }
}

void RemotePlayerComponent::UpdateSprintAnim(float speed)
{
    float factor = GetRunSpeedFactor(m_weaponComponent, CBulletTime::GetInstance()->IsActive()) * speed;
    if (CGameSettings::GetInstance()->m_unk_14)
        factor *= 3.0f;
    if (MpManager::GetInstance()->IsMultiplayerGame())
        factor *= MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->GetSprintAnimFactor();
    m_playerAnimationComponent->StateAnimSetSpeed(16, factor);
}

void RemotePlayerComponent::UpdateRunAnim(float speed)
{
    float factor = GetRunSpeedFactor(m_weaponComponent, CBulletTime::GetInstance()->IsActive()) * speed;
    if (MpManager::GetInstance()->IsMultiplayerGame())
        factor *= MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->GetRunAnimFactor();
    m_playerAnimationComponent->StateAnimSetSpeed(4, factor);
    m_playerAnimationComponent->StateAnimSetSpeed(5, factor);
    m_playerAnimationComponent->StateAnimSetSpeed(6, factor);
    m_playerAnimationComponent->StateAnimSetSpeed(7, factor);
}

void RemotePlayerComponent::Update(int deltaTime)
{
    UpdateRandomTalkSounds(deltaTime);
    if (m_unk_34 > 0)
        m_unk_34 -= deltaTime;
    if (m_weaponComponent)
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;

    if (m_unk_38 != MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94) {
        m_unk_6F = (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94 & STATE_RUN) != 0;
        m_unk_70 = (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94 & STATE_ROLL) != 0;
        m_unk_71 = (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94 & STATE_CROUCH) != 0;
        m_unk_72 = (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94 & STATE_CROUCHED_MOVE) != 0;
        m_unk_73 = (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94 & STATE_SPRINT) != 0;
        m_unk_74 = (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94 & STATE_SHOOT) != 0;
        m_unk_75 = (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94 & STATE_BULLET_TIME) != 0;

        if (m_unk_73 && !(m_unk_38 & STATE_SPRINT))
            m_weaponComponent->SetVisible(false);
        else if (!m_unk_73 && (m_unk_38 & STATE_SPRINT))
            m_weaponComponent->SetVisible(true);

        if (m_unk_71 && !(m_unk_38 & STATE_CROUCH))
            VoxSoundManager::GetInstance()->Play("sfx_mc_crouch_down_mp", IComponent::m_gameObject->GetPosition(), 0, false);
        else if (!m_unk_71 && (m_unk_38 & STATE_CROUCH))
            VoxSoundManager::GetInstance()->Play("sfx_mc_crouch_up_mp", IComponent::m_gameObject->GetPosition(), 0, false);

        m_unk_38 = MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_94;
    }

    if (m_weaponComponent && (!m_unk_74 || IComponent::m_gameObject->IsDead()))
        m_weaponComponent->StopPlayingShootSound(IComponent::m_gameObject->IsDead());

    glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
    position = MpManager::GetInstance()->GetNextRenderPosition(m_unk_14);
    int renderDelay = MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_4C;
    float perkScale;
    int time = S_GetTime();
    MpManager *manager = MpManager::GetInstance();
    manager->m_unk_4510[m_unk_14]->m_unk_48 = time - manager->m_unk_4C - renderDelay;

    MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_5C.push_back(PlayerPosition(position, S_GetTime() - MpManager::GetInstance()->m_unk_4C));
    while (MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_5C.size() >= MAX_POSITIONS)
        MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_5C.erase(MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_5C.begin());

    if (IComponent::m_gameObject->IsDead())
        return;

    CGameObject *object = IComponent::m_gameObject;
    if (m_unk_70) {
        MoveTo(position);
        float angle = NormalizeAngle(m_unk_68 - IComponent::m_gameObject->m_unk_64.Z);
        glitch::core::vector2df roll(0.0f, 1.0f);
        roll.rotateBy(angle);
        UpdateRollIntensity(roll);
        IComponent::m_gameObject->m_targetableComponent->ReinitCollisionBodies(2, angle);
    } else {
        if (m_unk_71)
            object->m_targetableComponent->ReinitCollisionBodies(1, 361.0f);
        else
            object->m_targetableComponent->ReinitCollisionBodies(0, 361.0f);

        float minPitch = -45.0f;
        float maxPitch = 45.0f;
        m_unk_80.smooth(MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_90, S_GetTime(), 0.9f, 250);
        float pitch = (glitch::core::clamp(m_unk_80.m_value, minPitch, maxPitch) + 45.0f) / 90.0f;
        float up = pitch * 2.0f - 1.0f;
        float down;
        float middle;
        if (up > 0.0f) {
            middle = 1.0f - up;
            down = 0.0f;
        } else {
            down = 1.0f - pitch * 2.0f;
            middle = 1.0f - down;
            up = 0.0f;
        }

        m_playerAnimationComponent->StateAnimStop(200);
        if ((position - IComponent::m_gameObject->GetPosition()).getLength() > 2.0f) {
            if (MoveTo(position)) {
                if (m_unk_73) {
                    m_playerAnimationComponent->StateAnimStart(16, 1.0f, 300);
                    UpdateSprintAnim(1.0f);
                } else {
                    if (m_unk_6F) {
                        if (m_unk_71) {
                            m_playerAnimationComponent->StateAnimStart(13, up, 300);
                            m_playerAnimationComponent->StateAnimStart(14, middle, 300);
                            m_playerAnimationComponent->StateAnimStart(15, down, 300);
                        } else {
                            m_playerAnimationComponent->StateAnimStart(5, up, 300);
                            m_playerAnimationComponent->StateAnimStart(6, middle, 300);
                            m_playerAnimationComponent->StateAnimStart(7, down, 300);
                        }
                    } else if (m_unk_71) {
                        m_playerAnimationComponent->StateAnimStart(12, 1.0f, 300);
                    } else {
                        m_playerAnimationComponent->StateAnimStart(4, 1.0f, 300);
                    }
                    UpdateRunAnim(1.0f);
                }
            }
        } else {
            m_unk_E0 = 1.0f;
            if (m_unk_6F) {
                if (m_unk_71) {
                    m_playerAnimationComponent->StateAnimStart(9, up, 300);
                    m_playerAnimationComponent->StateAnimStart(10, middle, 300);
                    m_playerAnimationComponent->StateAnimStart(11, down, 300);
                } else {
                    m_playerAnimationComponent->StateAnimStart(1, up, 300);
                    m_playerAnimationComponent->StateAnimStart(2, middle, 300);
                    m_playerAnimationComponent->StateAnimStart(3, down, 300);
                }
            } else if (m_unk_71) {
                m_playerAnimationComponent->StateAnimStart(8, 1.0f, 300);
            } else {
                m_playerAnimationComponent->StateAnimStart(0, 1.0f, 300);
            }
        }

        if (m_unk_6D) {
            float duration = m_playerAnimationComponent->GetReloadingAnimDuration();
            int reloadTime = GetReloadTime(m_weaponComponent, CBulletTime::GetInstance()->IsActive());
            float scale = 1.0f;
            if (!m_weaponComponent->IsShotgun())
                scale = duration / reloadTime;
            if (MpManager::GetInstance()->IsMultiplayerGame()) {
                perkScale = MpManager::GetInstance()->GetMpPlayer(IComponent::m_gameObject)->GetReloadAnimScale();
                scale *= perkScale;
            }
            m_playerAnimationComponent->SetReloadingAnimScale(scale);
        }
    }

    if (m_unk_74 && !m_playerAnimationComponent->ShootAnimRunning() && !m_unk_6E && !m_unk_6D) {
        float weight = 1.0f;
        if (m_unk_75)
            weight = 0.2f;
        char animation[64] = {0};
        strcpy(animation, SHOOT_ANIM_NAMES[m_weaponComponent->m_componentWeapon->m_unk_8 * 6 + m_unk_71]);
        if (m_weaponComponent->m_componentWeapon->m_unk_C && !m_weaponComponent->m_unk_79)
            strcat(animation, "_left");
        m_playerAnimationComponent->ShootAnimStart(animation, false, 1.0f, weight);
        int rate = m_weaponComponent->GetFireRate(CBulletTime::GetInstance()->IsActive());
        int duration = m_playerAnimationComponent->GetShootingAnimDuration();
        float pumpTime = m_weaponComponent->IsShotgun() ? 1000.0f : 0.0f;
        m_playerAnimationComponent->SetShootAnimScale((duration + pumpTime) / rate);
    }

    if (m_playerAnimationComponent->TorsoAnimFinished()) {
        m_unk_6D = false;
        m_unk_6E = false;
    }
}

void RemotePlayerComponent::Respawn()
{
    MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_1C = false;
    float maxHealth = IComponent::m_gameObject->m_healthComponent->GetMaxHealth();
    IComponent::m_gameObject->m_healthComponent->m_unk_14 = maxHealth;
    IComponent::m_gameObject->m_targetableComponent->ReInit();
    IComponent::m_gameObject->m_targetableComponent->ReinitCollisionBodies(0, 361.0f);
    ResetComponent();
    Init();
    MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_5C.clear();
    MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_50.clear();
    const glitch::core::vector3df &current = IComponent::m_gameObject->GetPosition();
    glitch::core::vector3df position(current.X, current.Y, current.Z);
    MpManager::GetInstance()->m_unk_4510[m_unk_14]->m_unk_68 = position;
}

void RemotePlayerComponent::PlayDeathSound() const
{
    std::string sounds[2] = {"sfx_mc_death_1_mp", "sfx_mc_death_2_mp"};
    int index = getRand(0, 1);
    VoxSoundManager::GetInstance()->Play(sounds[index].c_str(), IComponent::m_gameObject->GetPosition(), 0, false);
}

void RemotePlayerComponent::Die(int animation)
{
    m_playerAnimationComponent->StateAnimStop(128);
    m_playerAnimationComponent->CommonAnimStart(MP_DEATH_ANIMS[animation], false, 1.0f, 300);
    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
    PlayDeathSound();
}

void RemotePlayerComponent::PlayHurtSound() const
{
    std::string sounds[5] = {"sfx_mc_hurt_1_mp", "sfx_mc_hurt_2_mp", "sfx_mc_hurt_3_mp", "sfx_mc_hurt_4_mp", "sfx_mc_hurt_5_mp"};
    int index = getRand(0, 4);
    VoxSoundManager::GetInstance()->Play(sounds[index].c_str(), IComponent::m_gameObject->GetPosition(), 0, false);
}

void RemotePlayerComponent::ReceiveDamage(const CDamage &)
{
    if (IComponent::m_gameObject->IsDead())
        return;
    if (!m_playerAnimationComponent->HurtAnimRunning()) {
        int group = m_weaponComponent->m_componentWeapon->m_unk_8;
        m_playerAnimationComponent->HurtAnimStart(HURT_ANIM_NAMES[random(2) + group * 2], false, 1.0f, 1.0f);
    }
    PlayHurtSound();
}

DEFINED_IN_HEADER(CComponentRemotePlayerComponent::~CComponentRemotePlayerComponent() {})

void CComponentRemotePlayerComponent::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadFloat();
    m_unk_1C = stream->ReadFloat();
    m_unk_20 = stream->ReadFloat();
    m_unk_24 = stream->ReadFloat();
    m_unk_28 = stream->ReadFloat();
    m_unk_2C = stream->ReadFloat();
    m_unk_30 = stream->ReadFloat();
    m_unk_34 = stream->ReadFloat();
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadFloat();
    m_unk_40 = stream->ReadFloat();
    m_unk_44 = stream->ReadFloat();
    m_unk_48 = stream->ReadFloat();
    m_unk_4C = stream->ReadFloat();
    m_unk_50 = stream->ReadInt();
    m_unk_54 = stream->ReadInt();
    m_unk_58 = stream->ReadInt();
}
