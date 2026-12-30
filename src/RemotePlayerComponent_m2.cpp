#include "game/RemotePlayerComponent.h"
#include "game/CBulletTime.h"
#include "game/CComponentWeapon.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CTargetableComponent.h"
#include "game/CWeaponComponent.h"
#include "game/EnemySoundsManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/PlayerPosition.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>
#include <string.h>

extern const char **g_00514994;

template <size_t N>
static inline __attribute__((always_inline))
bool EventNameEquals(const char *name, const char (&expected)[N])
{
    for (size_t index = 0; index < N; ++index) {
        if (name[index] != expected[index])
            return false;
    }
    return true;
}

int getRand(int, int);
int random(int);
int random(int, int);

void RemotePlayerComponent::OnEvent(int event, const void *data)
{
    if (event == 7 || event == 10) {
        if (event == 10 && m_weaponComponent) {
            m_weaponComponent->m_gameObject = IComponent::m_gameObject;
            m_weaponComponent->StopPlayingShootSound(true);
        }
        ReceiveDamage(*static_cast<const CDamage *>(data));
        return;
    }

    if (event != 5)
        return;

    const char *eventName = *static_cast<const char *const *>(data);
    if (EventNameEquals(eventName, "SPECIAL_JUMP_HIT_GROUND")) {
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play(
            "sfx_body_roll_concrete_mp", IComponent::m_gameObject->m_unk_58,
            0, false);
        return;
    }

    if (EventNameEquals(eventName, "MC_BODY_ROLL")) {
        PlayBodyRollSound();
        return;
    }

    if (EventNameEquals(eventName, "SHOTGUN_FIRE_END")) {
        if (!m_unk_75 && !m_playerAnimationComponent->TorsoAnimRunning()) {
            m_unk_6E = !m_weaponComponent->IsBenelli();
            m_playerAnimationComponent->TorsoAnimStart(
                g_00514994[m_unk_3C], false, 1.0f, 300);

            if (!CBulletTime::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
                       "../../src/Game/Gameplay/BulletTime.h");
            bool bulletTimeActive = CBulletTime::Singleton->IsActive();
            int fireRate = m_weaponComponent->GetFireRate(bulletTimeActive);
            int duration = m_playerAnimationComponent->GetShootingAnimDuration();
            m_playerAnimationComponent->SetReloadingAnimScale(
                (static_cast<float>(duration) + 1000.0f) /
                static_cast<float>(fireRate));
            m_weaponComponent->PlayPumpSound();
        }
        return;
    }

    if (EventNameEquals(eventName, "RELOAD_END")) {
        if (m_unk_6D && m_weaponComponent->IsShotgun() &&
            !m_weaponComponent->IsBenelli() && !m_unk_75) {
            m_playerAnimationComponent->TorsoAnimStop(30);
            m_playerAnimationComponent->TorsoAnimStart(
                "mc_remington_aim_reload_end", false, 1.0f, 100);
        }
        return;
    }

    if (EventNameEquals(eventName, "MC_SND_STEP")) {
        PlayFootstepSound();
    }
}

void RemotePlayerComponent::UpdateRandomTalkSounds(int delta)
{
    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton->m_unk_4510[m_unk_14]->m_unk_1C)
        return;

    if (m_unk_78 >= delta) {
        m_unk_78 -= delta;
        return;
    }

    if (!IComponent::m_gameObject->m_unk_13C)
        return;

    if (CLevel::GetLevel()->GetPlayer() == IComponent::m_gameObject)
        return;

    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton->IsTeamGame()) {
        int localPlayerIndex =
            CLevel::GetLevel()->GetPlayerComponent()->m_unk_170;

        if (!MpManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");

        MpManager *manager = MpManager::Singleton;
        if (manager->m_unk_4510[localPlayerIndex]->m_unk_18 == 1) {
            int remotePlayerIndex = m_unk_14;
            if (manager->m_unk_4510[remotePlayerIndex]->m_unk_18 != 1) {
                glitch::core::vector3df position =
                    IComponent::m_gameObject->m_unk_58;
                int soundType = CLevel::GetLevel()->m_unk_E0[m_unk_7C];
                EnemySoundsManager::GetInstance()->PlayTalkSound(
                    soundType, position, remotePlayerIndex, 0, false);
            } else if (random(3) == 0) {
                glitch::core::vector3df position =
                    IComponent::m_gameObject->m_unk_58;
                int soundType = CLevel::GetLevel()->m_unk_E0[m_unk_7C];
                EnemySoundsManager::GetInstance()->PlaySupportSound(
                    soundType, position);
            }
        } else {
            int remotePlayerIndex = m_unk_14;
            if (manager->m_unk_4510[remotePlayerIndex]->m_unk_18 == 1) {
                glitch::core::vector3df position =
                    IComponent::m_gameObject->m_unk_58;
                int soundType = CLevel::GetLevel()->m_unk_E0[m_unk_7C];
                EnemySoundsManager::GetInstance()->PlayTalkSound(
                    soundType, position, remotePlayerIndex, 0, false);
            }
        }
    } else {
        int remotePlayerIndex = m_unk_14;
        glitch::core::vector3df position = IComponent::m_gameObject->m_unk_58;
        int soundType = CLevel::GetLevel()->m_unk_E0[m_unk_7C];
        EnemySoundsManager::GetInstance()->PlayTalkSound(
            soundType, position, remotePlayerIndex, 0, false);
    }

    m_unk_78 = random(20000, 30000);
}

void RemotePlayerComponent::UpdateSprintAnim(float factor)
{
    if (!CBulletTime::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
               "../../src/Game/Gameplay/BulletTime.h");
    bool bulletTimeActive = CBulletTime::Singleton->IsActive();

    float speed = bulletTimeActive
        ? m_weaponComponent->m_componentWeapon->m_unk_2C
        : m_weaponComponent->m_componentWeapon->m_unk_28;
    speed *= factor;

    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    if (CGameSettings::Singleton->m_unk_14)
        speed *= 3.0f;

    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsMultiplayerGame()) {
        if (!MpManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        MpManager *manager = MpManager::Singleton;
        MpPlayer *player = manager->m_unk_4510[manager->m_unk_4];
        speed *= player->GetSprintAnimFactor();
    }

    m_playerAnimationComponent->StateAnimSetSpeed(0x10, speed);
}

void RemotePlayerComponent::UpdateRunAnim(float factor)
{
    if (!CBulletTime::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
               "../../src/Game/Gameplay/BulletTime.h");
    bool bulletTimeActive = CBulletTime::Singleton->IsActive();

    float speed = bulletTimeActive
        ? m_weaponComponent->m_componentWeapon->m_unk_2C
        : m_weaponComponent->m_componentWeapon->m_unk_28;
    speed *= factor;

    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsMultiplayerGame()) {
        if (!MpManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        MpManager *manager = MpManager::Singleton;
        MpPlayer *player = manager->m_unk_4510[manager->m_unk_4];
        speed *= player->GetRunAnimFactor();
    }

    m_playerAnimationComponent->StateAnimSetSpeed(4, speed);
    m_playerAnimationComponent->StateAnimSetSpeed(5, speed);
    m_playerAnimationComponent->StateAnimSetSpeed(6, speed);
    m_playerAnimationComponent->StateAnimSetSpeed(7, speed);
}

void RemotePlayerComponent::Respawn()
{
    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    MpManager::Singleton->m_unk_4510[m_unk_14]->m_unk_1C = false;

    float maxHealth =
        IComponent::m_gameObject->m_healthComponent->GetMaxHealth();
    IComponent::m_gameObject->m_healthComponent->m_unk_14 = maxHealth;

    IComponent::m_gameObject->m_targetableComponent->ReInit();
    IComponent::m_gameObject->m_targetableComponent->ReinitCollisionBodies(
        0, 361.0f);

    ResetComponent();
    Init();

    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    MpPlayer *player = MpManager::Singleton->m_unk_4510[m_unk_14];
    player->m_unk_5C.clear();

    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    player = MpManager::Singleton->m_unk_4510[m_unk_14];
    player->m_unk_50.clear();

    glitch::core::vector3df position = IComponent::m_gameObject->m_unk_58;

    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    player = MpManager::Singleton->m_unk_4510[m_unk_14];
    player->m_unk_68 = position.X;
    player->m_unk_6C = position.Y;
    player->m_unk_70 = position.Z;
}

void RemotePlayerComponent::PlayHurtSound() const
{
    std::string sounds[5] = {
        "sfx_mc_hurt_1_mp",
        "sfx_mc_hurt_2_mp",
        "sfx_mc_hurt_3_mp",
        "sfx_mc_hurt_4_mp",
        "sfx_mc_hurt_5_mp"
    };
    int soundIndex = getRand(0, 4);
    const char *sound = sounds[soundIndex].c_str();

    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(
        sound, IComponent::m_gameObject->m_unk_58, 0, false);
}
