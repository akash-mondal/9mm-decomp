#include "game/CHealthComponent.h"
#include "game/CBulletTime.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CUpgradesManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"

extern int random(int);

struct CSoldierAIComponent {
    void DropBloodDecal();
};

struct CEnemySoundsComponent {
    void PlayHurtSound() const;
    void PlayDieSound() const;
};

struct CGameCamera {
    void StartDeathCamera(CGameObject*);
};

struct PlayerComponent {
    int GetTargetedByCount();
    bool IsWatchingCinematic();
    char pad_0[0x180];
    int m_unk_180; // +0x180
    char pad_184[0x289];
    bool m_unk_40D; // +0x40D
};

static inline CGameSettings* GetGameSettings()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    return CGameSettings::Singleton;
}

static inline VoxSoundManager* GetVoxSoundManager()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

static inline CBulletTime* GetBulletTime()
{
    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 16, "../../src/Game/Gameplay/BulletTime.h");
    }
    return CBulletTime::Singleton;
}

static inline MpManager* GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

static inline CGameProgress* GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

void CHealthComponent::GoToHurtState(const CDamage& damage)
{
    if (m_unk_D8 >= 0) {
        m_gameObject->SwitchMaterials(m_unk_D8);
        m_gameObject->SetMaterialsParamf(m_unk_D8, "TexFactorY", -0.5f);
        m_unk_DC = 250;
    }

    IComponentEventListener** listeners = reinterpret_cast<IComponentEventListener**>(m_unk_38.pad_0);
    for (int i = 0; i < m_unk_38.m_unk_30; ++i) {
        listeners[i]->OnEvent(7, &damage);
    }

    if (damage.m_unk_4 == 3 || GetGameSettings()->m_unk_C) {
        if (random(100) <= 79 && m_gameObject->m_unk_F0) {
            m_gameObject->m_unk_F0->DropBloodDecal();
        }
    }

    if (!damage.m_unk_2D) {
        GetVoxSoundManager()->PlayEvent("env_bi_flesh", m_gameObject->m_unk_58, 0);
        if (m_gameObject->GetComponent(0x2E)) {
            reinterpret_cast<CEnemySoundsComponent*>(m_gameObject->GetComponent(0x2E))->PlayHurtSound();
        }
    }

    m_unk_18 = 1;
}

void CHealthComponent::GoToDeathState(const CDamage& damage)
{
    IComponentEventListener** listeners = reinterpret_cast<IComponentEventListener**>(m_unk_A0.pad_0);
    for (int i = 0; i < m_unk_A0.m_unk_30; ++i) {
        listeners[i]->OnEvent(10, &damage);
    }

    if (m_gameObject->GetComponent(0x2E)) {
        reinterpret_cast<CEnemySoundsComponent*>(m_gameObject->GetComponent(0x2E))->PlayDieSound();
    }

    m_unk_18 = 2;

    if (static_cast<unsigned int>(m_gameObject->m_unk_7C - 0x13AB) >= 4) {
        DropAnyItems();
        DropBloodStain();
    }

    if (m_gameObject->GetComponent(0x2D) && m_gameObject->m_pool != 0) {
        CLevel::GetLevel()->m_unk_250 -= 1;
    }

    int roll = random(100);
    int targetedBy = CLevel::GetLevel()->GetPlayerComponent()->GetTargetedByCount();
    bool bulletTime = GetBulletTime()->IsActive();
    int hitType = damage.m_unk_C;

    IComponent* comp9 = m_gameObject->GetComponent(9);
    bool doDeathCam = false;
    bool skipLock = false;
    if (comp9 != 0 && comp9->m_gameObject != 0) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D = true;
        doDeathCam = true;
        skipLock = true;
    } else if (GetGameSettings()->m_unk_61 && CLevel::GetLevel()->m_unk_16A) {
        if (roll < 2 || (targetedBy == 1 && roll < 20) || (bulletTime && roll < 5) || (hitType == 1 && roll <= 9)) {
            doDeathCam = true;
        }
    }

    if (GetMpManager()->IsMultiplayerGame()) {
        return;
    }

    if (!doDeathCam || CLevel::GetLevel()->m_unk_71 || CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D = true;
    } else if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D &&
               CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != 9) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D = skipLock;
        CLevel::GetLevel()->m_gameCamera->StartDeathCamera(m_gameObject);
    }

    if (damage.m_gameObject && damage.m_gameObject->m_unk_175) {
        int maxCharge = GetBulletTime()->GetMaximumCharge();
        GetBulletTime()->AddCharge(maxCharge / 8);
        bool isMp = GetMpManager()->IsMultiplayerGame();
        GetGameProgress()->m_upgradesManager.GiveRewardKill(doDeathCam, isMp);
    }
}
