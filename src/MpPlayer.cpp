#include "game/MpPlayer.h"
#include "game/CArmorManager.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/IComponent.h"
#include "game/MpManager.h"
#include "game/PlayerPosition.h"
#include "game/RemotePlayerComponent.h"

namespace Menus {
void OnArmorEquipped(int armor);
}
int random(int low, int high);

enum { COMPONENT_REMOTE_PLAYER = 0x22 };

enum ESkill {
    SKILL_HEALTH_REGEN_1 = 1,
    SKILL_HEALTH_REGEN_3 = 3,
    SKILL_RELOAD_1 = 4,
    SKILL_RELOAD_3 = 6,
    SKILL_RUN_1 = 7,
    SKILL_RUN_3 = 9,
    SKILL_DAMAGE_1 = 10,
    SKILL_DAMAGE_3 = 12,
    SKILL_SPRINT_1 = 13,
    SKILL_SPRINT_3 = 15
};

static const float E_SKILL_VALUES[] = {
    0.0f, 1.33f, 1.66f, 2.0f, 2.0f, 3.0f, 5.0f, 1.15f, 1.3f, 1.45f, 5.0f, 10.0f, 15.0f, 1.15f, 1.3f, 1.45f
};

static inline int GetLocalPlayerId(const MpManager *manager)
{
    return manager->m_unk_4;
}

void MpPlayer::ResetStatistics()
{
    m_unk_20 = 0;
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_unk_30 = 0;
    m_unk_34 = 0;
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
}

float MpPlayer::GetRunAnimFactor()
{
    if (m_unk_8 >= SKILL_RUN_1 && m_unk_8 <= SKILL_RUN_3)
        return E_SKILL_VALUES[m_unk_8];
    return 1.0f;
}

float MpPlayer::GetSprintAnimFactor()
{
    if ((m_unk_8 >= SKILL_RUN_1 && m_unk_8 <= SKILL_RUN_3) || (m_unk_8 >= SKILL_SPRINT_1 && m_unk_8 <= SKILL_SPRINT_3))
        return E_SKILL_VALUES[m_unk_8];
    return 1.0f;
}

float MpPlayer::GetReloadAnimScale()
{
    if (m_unk_8 >= SKILL_RELOAD_1 && m_unk_8 <= SKILL_RELOAD_3)
        return E_SKILL_VALUES[m_unk_8];
    return 1.0f;
}

float MpPlayer::GetHealthRegenFactor()
{
    if (m_unk_8 >= SKILL_HEALTH_REGEN_1 && m_unk_8 <= SKILL_HEALTH_REGEN_3)
        return E_SKILL_VALUES[m_unk_8];
    return 1.0f;
}

float MpPlayer::GetDamageFactor()
{
    if (m_unk_8 >= SKILL_DAMAGE_1 && m_unk_8 <= SKILL_DAMAGE_3) {
        if (random(0, 100) < E_SKILL_VALUES[m_unk_8])
            return 2.0f;
    }
    return 1.0f;
}

RemotePlayerComponent *MpPlayer::GetRemotePlayerComponent()
{
    CGameObject *gameObject = m_gameObject;
    if (gameObject) {
        return static_cast<RemotePlayerComponent *>(gameObject->GetComponent(0x22));
    }
    return 0;
}

MpPlayer::~MpPlayer()
{
    m_unk_5C.clear();
    m_unk_50.clear();
    if (m_armorManager) {
        delete m_armorManager;
        m_armorManager = 0;
    }
    if (m_gameObject) {
        delete m_gameObject;
        m_gameObject = 0;
    }
}

MpPlayer::MpPlayer(int id, int slot)
    : m_gameObject(0), m_armorManager(0), m_unk_8(0), m_unk_C(id), m_unk_10(-1), m_unk_14(slot), m_unk_1C(false), m_unk_20(0),
      m_unk_24(0), m_unk_28(0), m_unk_2C(0), m_unk_30(false), m_unk_34(0), m_unk_38(0), m_unk_3C(0), m_unk_40(0), m_unk_44(0),
      m_unk_48(0), m_unk_78(0), m_unk_7C(0), m_unk_80(0), m_unk_88(0)
{
    m_armorManager = new CArmorManager();
    m_unk_18 = 0;
}

int MpPlayer::GetIndexOfPositionInTime(std::vector<PlayerPosition> &positions, int time)
{
    const int count = positions.size();
    if (count == 0)
        return -1;
    for (int i = count - 1; i >= 0; --i) {
        if (positions[i].m_unk_C <= time)
            return i;
    }
    return -1;
}

glitch::core::vector3df MpPlayer::GetPositionInTime(std::vector<PlayerPosition> &positions, int time)
{
    const int count = positions.size();
    if (positions.size() <= 1)
        return m_gameObject->m_unk_58;

    unsigned int index = 0;
    int i = count - 1;
    for (; i >= 0; --i) {
        if (positions[i].m_unk_C == time)
            return positions[i].m_unk_0;
        if (positions[i].m_unk_C < time)
            break;
    }
    if (i >= 0)
        index = i;

    if (index == static_cast<int>(count) - 1) {
    const PlayerPosition &to = positions[index];
    const PlayerPosition &from = positions[index - 1];
    const float elapsed = time - from.m_unk_C;
    const float inverseDuration = 1.0f / (to.m_unk_C - from.m_unk_C);
    return positions[index - 1].m_unk_0 + (to.m_unk_0 - from.m_unk_0) * elapsed * inverseDuration;
    }
    const PlayerPosition &to = positions[index + 1];
    const PlayerPosition &from = positions[index];
    const float elapsed = time - from.m_unk_C;
    const float inverseDuration = 1.0f / (to.m_unk_C - from.m_unk_C);
    return positions[index].m_unk_0 + (to.m_unk_0 - from.m_unk_0) * elapsed * inverseDuration;
}

void MpPlayer::Reset()
{
    m_unk_2C = 0;
    m_unk_78 = 0;
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_unk_88 = 0;
    m_unk_50.clear();
    m_unk_5C.clear();
    m_unk_48 = 0;
    ResetStatistics();
}

int MpPlayer::GetXPGain(int)
{
    if (!MpManager::GetInstance()->IsMultiplayerGame() || !MpManager::GetInstance()->IsServer())
        return 0;
    MpManager::GetInstance();
    return 0;
}

int MpPlayer::GetPlayerLevel()
{
    MpManager **mpManager = static_cast<MpManager **>(&MpManager::Singleton);
    int number = m_unk_34;
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    }
    int number2 = (*mpManager)->MP_GetPlayerLevel(number);
    return number2;
}

void MpPlayer::OnDeath(MpPlayer *killer, int weapon)
{
    m_unk_28 = 0;
    ++m_unk_3C;

    const int killerId = killer->m_unk_C;
    const int id = m_unk_C;
    const bool sameTeam = MpManager::GetInstance()->IsTeamGame() && killer->m_unk_18 == m_unk_18;
    if (killerId != id && !sameTeam)
        m_unk_20 = killer;

    if (m_gameObject) {
        m_gameObject->SetHealth(0.0f);
        RemotePlayerComponent *remotePlayer = GetRemotePlayerComponent();
        if (remotePlayer)
            remotePlayer->Die(weapon);
    }

    if (m_gameObject == CLevel::GetLevel()->GetPlayer()) {
        CGameProgress::GetInstance()->m_trophyManager.OnMpDeath();
        Menus::OnArmorEquipped(4);
    }
}

void MpPlayer::OnKill(MpPlayer *other, int score, int flags)
{
    if (m_unk_C == other->m_unk_C)
        return;

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton->IsTeamGame() && m_unk_18 == other->m_unk_18)
    {
        m_unk_38--;
        m_unk_44 = 0;
        return;
    }

    m_unk_38++;
    m_unk_34 += score;

    int playerId = m_unk_C;
    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    if (playerId == GetLocalPlayerId(MpManager::Singleton))
    {
        if (CGameProgress::Singleton[0] == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
        CGameProgress::Singleton[0]->m_trophyManager.OnXpGained(score);
    }

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsTeamGame())
    {
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        MpManager::Singleton->m_unk_2C[m_unk_18 - 1]++;
    }

    if ((flags & 4) != 0)
        m_unk_44++;
    else
        m_unk_44 = 0;

    if (m_gameObject == CLevel::GetLevel()->GetPlayer())
    {
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        if (MpManager::Singleton->IsOnline())
        {
            if (MpManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
            if (MpManager::Singleton->m_unk_28 == 0)
            {
                if (CGameProgress::Singleton[0] == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
                CGameProgress::Singleton[0]->m_upgradesManager.GiveRewardKill(false, true);
            }
        }

        if (CGameProgress::Singleton[0] == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
        CGameProgress::Singleton[0]->m_trophyManager.OnMpKill((flags & 1) != 0);
    }

    m_unk_24 = other;
}
