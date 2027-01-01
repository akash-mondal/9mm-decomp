#include "game/CComponentHealth.h"
#include "game/CMemoryStream.h"
#include "game/CContainerAnimation.h"
#include "game/CContainerAnimation_.h"
#include "game/CContainerAnimation__.h"
#include "game/CArmorManager.h"
#include "game/CTargetableComponent.h"
#include "game/EnemySoundsManager.h"
#include "game/MpPlayer.h"
#include "game/RemotePlayerComponent.h"
#include <algorithm>
#include "game/CHealthComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/MpManager.h"
#include "game/CBulletTime.h"
#include "game/CDamage.h"
#include "game/CEnemySoundsComponent.h"
#include "game/CGameCamera.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CMeleeCombatComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CUpgradesManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "game/CItemsDroppableComponent.h"

int random(int);
int random(int, int);
int S_GetTime();
namespace Menus { void OnArmorHit(); }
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
;

DEFINED_IN_HEADER(CComponentHealth::~CComponentHealth() {})

void CComponentHealth::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadChar() != 0;
    m_unk_C = stream->ReadInt();

    int count1 = stream->ReadInt();
    m_unk_10.clear();
    for (int i = 0; i < count1; ++i) {
        m_unk_10.push_back(CContainerAnimation());
        m_unk_10.back().Load(stream);
    }

    int count2 = stream->ReadInt();
    m_unk_1C.clear();
    for (int i = 0; i < count2; ++i) {
        m_unk_1C.push_back(CContainerAnimation_());
        m_unk_1C.back().Load(stream);
    }

    int count3 = stream->ReadInt();
    m_unk_28.clear();
    for (int i = 0; i < count3; ++i) {
        m_unk_28.push_back(CContainerAnimation__());
        m_unk_28.back().Load(stream);
    }

    stream->ReadString(m_unk_34);
    stream->ReadString(m_unk_38);
    stream->ReadString(m_unk_3C);
    stream->ReadString(m_unk_40);
}

void CContainerAnimation_::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
}

void CContainerAnimation__::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
}

bool CHealthComponent::CanBeParalyzed()
{
    return false;
}

void CHealthComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentHealth = new CComponentHealth();
        m_componentHealth->Load(stream);
    } else {
        m_componentHealth = static_cast<CComponentHealth *>(m_unk_8);
    }

    if (m_componentHealth == 0)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 95,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/HealthComponent.cpp");
}

void CHealthComponent::GoToDeathState(const CDamage& damage)
{
    int targetedBy;
    int hitType;
    int roll;
    bool bulletTime;
    bool doDeathCam = false;
    bool skipLock = false;
    int maxCharge;

    for (int i = 0; i < m_unk_A0.m_unk_30; ++i) {
        m_unk_A0.pad_0[i]->OnEvent(10, &damage);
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

    roll = random(100);
    targetedBy = CLevel::GetLevel()->GetPlayerComponent()->GetTargetedByCount();
    bulletTime = GetBulletTime()->IsActive();
    hitType = damage.m_unk_C;

    CMeleeCombatComponent* melee = static_cast<CMeleeCombatComponent*>(m_gameObject->GetComponent(9));
    if (melee != 0 && melee->m_unk_14 != 0) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D = true;
        doDeathCam = true;
        skipLock = true;
    } else {
        doDeathCam = GetGameSettings()->m_unk_61 && CLevel::GetLevel()->m_unk_16A &&
                     (roll < 2 || (targetedBy == 1 && roll < 20) ||
                      (bulletTime && roll < 5) || (hitType == 1 && roll <= 9));
        skipLock = false;
    }

    if (GetMpManager()->IsMultiplayerGame()) {
        return;
    }

    if (doDeathCam && !CLevel::GetLevel()->m_unk_71 &&
        !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
        if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D &&
            CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != 9) {
            CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D = skipLock;
            CLevel::GetLevel()->m_gameCamera->StartDeathCamera(m_gameObject);
        }
    } else {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_40D = true;
    }

    if (damage.m_gameObject && damage.m_gameObject->m_unk_175) {
        maxCharge = GetBulletTime()->GetMaximumCharge();
        GetBulletTime()->AddCharge(maxCharge / 8);
        GetGameProgress()->m_upgradesManager.GiveRewardKill(
            doDeathCam, GetMpManager()->IsMultiplayerGame());
    }
}

static inline bool IsLocalPlayer(const MpManager *manager, int player)
{
    return player == manager->m_unk_4;
}

static inline int GetVoiceType(const CLevel *level, int character)
{
    return level->m_unk_E0[character];
}

enum { KILL_HEADSHOT = 1, KILL_STREAK = 2, KILL_DOUBLE = 4, KILL_REVENGE = 8 };

static const int KILL_BONUS_TIME = 15000;

static inline bool IsValidKill(const MpPlayer *victim, const MpPlayer *killer)
{
    if (victim && killer)
        return true;
    return false;
}

void CHealthComponent::ReceiveDamage(CDamage &damage)
{
    if (!MpManager::GetInstance()->IsMultiplayerGame()) {
        if (m_gameObject->m_unk_175) {
            switch (CGameSettings::GetInstance()->m_unk_58) {
            case 0:
                damage.m_unk_0 *= 0.9f;
                break;
            case 1:
                damage.m_unk_0 *= 0.92f;
                break;
            case 2:
                damage.m_unk_0 *= 0.93f;
                break;
            case 3:
                damage.m_unk_0 *= 0.94f;
                break;
            }
        } else if (damage.m_gameObject && damage.m_gameObject->m_unk_175 && m_gameObject->m_targetableComponent && m_gameObject->m_targetableComponent->IsFriendly()) {
            return;
        }
    }

    if (m_unk_14 <= 0.0f)
        return;

    if (CGameSettings::GetInstance()->m_unk_13 && m_gameObject->m_unk_175 && !MpManager::GetInstance()->IsMultiplayerGame()) {
        const float maxDamage = std::max(0.0f, m_componentHealth->m_unk_4 * -0.3f + m_unk_14);
        damage.m_unk_0 = std::min(damage.m_unk_0, maxDamage);
        CGameProgress::GetInstance()->m_trophyManager.OnBulletDamage();
    }

    if (!m_immortal) {
        if (MpManager::GetInstance()->IsMultiplayerGame()) {
            MpPlayer *player = MpManager::GetInstance()->GetMpPlayer(m_gameObject);
            if (player) {
                CArmorManager *armor;
                if (IsLocalPlayer(MpManager::GetInstance(), player->m_unk_C))
                    armor = CGameProgress::GetInstance()->m_upgradesManager.m_armorManager;
                else
                    armor = MpManager::Singleton->m_unk_4510[player->m_unk_C]->m_armorManager;
                if (armor->IsArmorActive()) {
                    armor->DecreaseArmor(damage.m_unk_0);
                    if (IsLocalPlayer(MpManager::GetInstance(), player->m_unk_C))
                        Menus::OnArmorHit();
                    if (MpManager::GetInstance()->IsServer() && !armor->IsArmorActive())
                        MpManager::GetInstance()->MP_ServerAddDestroyArmorMessage(player->m_unk_C);
                    GoToHurtState(damage);
                    return;
                }
                player->m_unk_2C = S_GetTime();
            }
        } else if (m_gameObject == CLevel::GetLevel()->GetPlayer() && CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->IsArmorActive()) {
            CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->DecreaseArmor(damage.m_unk_0);
            Menus::OnArmorHit();
            GoToHurtState(damage);
            return;
        }
        m_unk_14 -= damage.m_unk_0;
        m_unk_D4 += damage.m_unk_0;
    }

    if (m_unk_14 <= 0.0f) {
        if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsServer()) {
            GoToDeathState(damage);
            MpPlayer *victim = MpManager::GetInstance()->GetMpPlayer(m_gameObject);
            MpPlayer *killer = MpManager::GetInstance()->GetMpPlayer(damage.m_gameObject);
            int deathInfo;
            int experience;
            if (IsValidKill(victim, killer)) {
                const int killerId = killer->m_unk_C;
                const int victimId = victim->m_unk_C;
                const bool isSameTeam = MpManager::GetInstance()->IsTeamGame() && killer->m_unk_18 == victim->m_unk_18;
                const int time = S_GetTime();
                int flags = damage.m_unk_C == 1 ? KILL_HEADSHOT : 0;
                if (killer->m_unk_30)
                    flags |= KILL_STREAK;
                if (time - killer->m_unk_28 < KILL_BONUS_TIME && !isSameTeam)
                    flags |= KILL_DOUBLE;
                if (victim->m_unk_24 && time - victim->m_unk_28 < KILL_BONUS_TIME && victim->m_unk_24->m_unk_C == killer->m_unk_C)
                    flags |= KILL_REVENGE;

                experience = 0;
                if (killerId != victimId) {
                    experience = isSameTeam ? 0 : killer->GetXPGain(flags);
                    killer->OnKill(victim, experience, flags);
                    if (!isSameTeam)
                        killer->m_unk_28 = time;
                }

                const int animation = random(0, 13);
                deathInfo = animation << 4 | flags;
                victim->m_unk_1C = true;
                victim->OnDeath(killer, animation);

                if (IsLocalPlayer(MpManager::GetInstance(), victim->m_unk_C)) {
                    const bool isSuicide = victim->m_unk_C == killer->m_unk_C;
                    CLevel::GetLevel()->m_gameCamera->StartKillCamera(damage.m_gameObject, isSuicide);

                    if (MpManager::GetInstance()->IsTeamGame() && random(1) == 0) {
                        const int localId = CLevel::GetLevel()->GetPlayerComponent()->m_unk_170;
                        MpManager *manager = MpManager::GetInstance();
                        const bool isFirstTeam = manager->m_unk_4510[localId]->m_unk_18 == 1;
                        int firstTeamSize;
                        int secondTeamSize;
                        manager->MP_GetNumberOfPlayersPerTeam(firstTeamSize, secondTeamSize);
                        const int teamSize = isFirstTeam ? firstTeamSize : secondTeamSize;
                        if (teamSize > 1) {
                            const int speaker = random(teamSize);
                            int index = 0;
                            for (unsigned int i = 0; i < MpManager::GetInstance()->m_unk_4510.size(); i++) {
                                MpPlayer *player = MpManager::Singleton->m_unk_4510[i];
                                if (player->m_unk_18 == (isFirstTeam ? 1 : 2)) {
                                    if (index == speaker) {
                                        if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_170 != player->m_unk_C)
                                            EnemySoundsManager::GetInstance()->PlaySorrowSound(GetVoiceType(CLevel::GetLevel(), MpManager::GetInstance()->m_unk_4510[i]->GetRemotePlayerComponent()->m_unk_7C), killer->m_gameObject->m_unk_58);
                                        break;
                                    }
                                    index++;
                                }
                            }
                        }
                    }

                    RemotePlayerComponent *remotePlayer = killer->GetRemotePlayerComponent();
                    if (remotePlayer)
                        EnemySoundsManager::GetInstance()->PlayKillSound(GetVoiceType(CLevel::GetLevel(), remotePlayer->m_unk_7C), killer->m_gameObject->m_unk_58, remotePlayer->m_unk_14);
                }
            } else {
                const int animation = random(0, 13);
                deathInfo = animation << 4;
                victim->m_unk_1C = true;
                victim->OnDeath(killer, animation);
                experience = 0;
            }
            MpManager::GetInstance()->MP_ServerAddDeadMessage(m_gameObject, damage.m_gameObject, damage.m_unk_8, experience, deathInfo);
        } else {
            if (CLevel::GetLevel()->GetPlayer() == damage.m_gameObject && m_gameObject->GetComponent(0x2d))
                CGameProgress::GetInstance()->m_trophyManager.OnSpKill(damage.m_unk_C == 1, damage.m_unk_4 == 6, damage.m_unk_8);
            GoToDeathState(damage);
        }
    } else {
        GoToHurtState(damage);
    }
}

void CHealthComponent::Init()
{
    m_unk_14 = m_componentHealth->m_unk_4 * GetHealthModifier();
    m_unk_18 = 0;
    m_unk_D4 = 0.0f;
    m_immortal = m_componentHealth->m_unk_8;

    if (m_unk_D8 == -1)
        m_unk_D8 = m_gameObject->AddMaterialToAllNodes(m_componentHealth->m_unk_34.c_str(),
                                                       m_componentHealth->m_unk_38.c_str());
    if (m_unk_E0 == -1)
        m_unk_E0 = m_gameObject->AddMaterialToAllNodes(m_componentHealth->m_unk_3C.c_str(),
                                                       m_componentHealth->m_unk_40.c_str());

    ReInit();
}

float CHealthComponent::GetMaxHealth() const
{
    return m_componentHealth->m_unk_4 * GetHealthModifier();
}

float CHealthComponent::GetHealthModifier() const
{
    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsMultiplayerGame() ||
        (!m_gameObject->m_unk_175 && m_gameObject->GetComponent(0x2D) == 0))
        return 1.0f;

    if (CGameSettings::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");

    int mode = CGameSettings::Singleton->m_unk_58;
    switch (mode) {
    case 1:
        if (m_gameObject->m_unk_175)
            return 0.93f;
        return 1.03f;
    case 2:
        if (m_gameObject->m_unk_175)
            return 0.89f;
        return 1.06f;
    case 3:
        if (m_gameObject->m_unk_175)
            return 0.6f;
        return 1.8f;
    }
    return 1.0f;
}

void CHealthComponent::GoToHurtState(const CDamage& damage)
{
    if (m_unk_D8 >= 0) {
        m_gameObject->SwitchMaterials(m_unk_D8);
        m_gameObject->SetMaterialsParamf(m_unk_D8, "TexFactorY", -0.5f);
        m_unk_DC = 250;
    }

    for (int i = 0; i < m_unk_38.m_unk_30; ++i) {
        m_unk_38.pad_0[i]->OnEvent(7, &damage);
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

void CHealthComponent::OnEvent(int event, const void *)
{
    if (event == 0)
        OnAnimationFinished();
}

void CHealthComponent::OnAnimationFinished()
{
    if (m_unk_18 == 1) {
        for (int i = 0; i < m_unk_38.m_unk_30; ++i)
            m_unk_38.pad_0[i]->OnEvent(8, 0);
        m_unk_18 = 0;
    } else if (m_unk_18 == 2) {
        for (int i = 0; i < m_unk_A0.m_unk_30; ++i)
            m_unk_A0.pad_0[i]->OnEvent(11, 0);
        m_unk_18 = 3;
    }

    m_gameObject->m_animationComponent->m_unk_170.RemoveComponent(this);
}

CHealthComponent::CHealthComponent(CGameObject *gameObject)
    : IComponent(gameObject),
      m_immortal(false),
      m_componentHealth(NULL),
      m_unk_14(0.0f),
      m_unk_18(0),
      m_unk_D8(-1),
      m_unk_DC(-1),
      m_unk_E0(-1),
      m_unk_E4(-1)
{
}

void CHealthComponent::ReInit()
{
    int firstCount;
    int secondCount;

    if (m_gameObject->m_animationComponent != NULL) {
        firstCount = m_componentHealth->m_unk_10.end() -
            m_componentHealth->m_unk_10.begin();
        m_unk_20.resize(firstCount);
        for (int i = 0; i != firstCount; ++i) {
            m_unk_20[i] = m_gameObject->m_animationComponent->GetAnimnationIdFromName(
                m_componentHealth->m_unk_10[i].m_unk_0.c_str());
        }

        secondCount = m_componentHealth->m_unk_28.end() -
            m_componentHealth->m_unk_28.begin();
        m_unk_2C.resize(secondCount);
        for (int i = 0; i != secondCount; ++i) {
            m_unk_2C[i] = m_gameObject->m_animationComponent->GetAnimnationIdFromName(
                m_componentHealth->m_unk_28[i].m_unk_0.c_str());
        }

        m_unk_1C = -1;
    }
}

void CHealthComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_14 <= 0.0f);
    stream->Write(m_immortal);
    stream->Write(m_unk_14);
}

bool CHealthComponent::IsObjectDead(void *object)
{
    if (object == NULL)
        return true;

    return static_cast<CHealthComponent *>(object)->m_unk_14 <= 0.0f;
}

CHealthComponent::~CHealthComponent()
{
    if (m_componentHealth != NULL && m_componentHealth != m_unk_8)
        delete m_componentHealth;
}

void CHealthComponent::DropAnyItems() const
{
    CItemsDroppableComponent *items =
        static_cast<CItemsDroppableComponent *>(m_gameObject->GetComponent(0x37));
    if (items != NULL)
        items->DropItems();
}

void CHealthComponent::DropBloodStain() const
{
    CSoldierAIComponent *soldierAI =
        static_cast<CSoldierAIComponent *>(m_gameObject->GetComponent(0x2d));
    if (soldierAI != NULL)
        soldierAI->DropBloodStain();
}

void CHealthComponent::Update(int delta)
{
    if (m_unk_1C >= 0)
        m_unk_1C -= delta;

    if (m_unk_DC >= 0) {
        int texFactorTimer = m_unk_DC - delta;
        m_unk_DC = texFactorTimer;
        m_gameObject->SetMaterialsParamf(
            m_unk_D8, "TexFactorY",
            static_cast<float>(texFactorTimer) * -0.004f + 0.5f);
        if (m_unk_DC < 0)
            m_gameObject->SwitchMaterials(0);
    }

    if (m_unk_E4 < 0)
        return;

    m_unk_E4 -= delta;
    m_gameObject->SetMaterialsParamf(
        m_unk_E0, "BlendFactor",
        static_cast<float>(m_unk_E4) * -0.00033333333f + 0.3f);
    if (m_unk_E4 < 0)
        m_gameObject->SetVisible(false);
}

void CHealthComponent::SaveLoad(CMemoryStream *stream)
{
    bool isDead;

    stream->Read(isDead);
    stream->Read(m_immortal);
    stream->Read(m_unk_14);

    if (isDead) {
        m_unk_14 = 0.0f;
        m_unk_18 = 3;
    }

    if (m_gameObject->m_unk_175) {
        float maxHealth = m_gameObject->GetMaxHealth();
        m_gameObject->SetHealth(maxHealth);
    }
}

void CHealthComponent::SetImmortal(bool immortal)
{
    m_immortal = immortal;
}

int CHealthComponent::GetType() const
{
    return 0x11;
}

void CHealthComponent::ResetComponent()
{
}
