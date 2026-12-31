#include "game/MpPlayer.h"
#include "game/CGameObject.h"
#include "game/PlayerPosition.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"
#include "game/IComponent.h"
#include "game/RemotePlayerComponent.h"



static inline int GetLocalPlayerId(const MpManager *manager)
{
    return manager->m_unk_4;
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

glitch::core::vector3df MpPlayer::GetPositionInTime(std::vector<PlayerPosition> &positions, int time)
{
    unsigned int count = positions.size();
    if (count <= 1)
        return m_gameObject->m_unk_58;

    for (int i = static_cast<int>(count) - 1; i >= 0; --i)
    {
        const PlayerPosition &current = positions[i];
        if (current.m_unk_C == time)
            return current.m_unk_0;

        if (current.m_unk_C < time)
        {
            const PlayerPosition &previous = positions[i - 1];
            if (i == static_cast<int>(count) - 1)
            {
                float factor = 1.0f / static_cast<float>(current.m_unk_C - previous.m_unk_C);
                float delta = static_cast<float>(time - previous.m_unk_C);
                return glitch::core::vector3df(
                    delta * (current.m_unk_0.X - previous.m_unk_0.X) * factor + previous.m_unk_0.X,
                    delta * (current.m_unk_0.Y - previous.m_unk_0.Y) * factor + previous.m_unk_0.Y,
                    delta * (current.m_unk_0.Z - previous.m_unk_0.Z) * factor + previous.m_unk_0.Z);
            }

            const PlayerPosition &next = positions[i + 1];
            float factor = 1.0f / static_cast<float>(next.m_unk_C - current.m_unk_C);
            float delta = static_cast<float>(time - current.m_unk_C);
            return glitch::core::vector3df(
                delta * (next.m_unk_0.X - current.m_unk_0.X) * factor + current.m_unk_0.X,
                delta * (next.m_unk_0.Y - current.m_unk_0.Y) * factor + current.m_unk_0.Y,
                delta * (next.m_unk_0.Z - current.m_unk_0.Z) * factor + current.m_unk_0.Z);
        }
    }

    const PlayerPosition &first = positions[0];
    const PlayerPosition &second = positions[1];
    float factor = 1.0f / static_cast<float>(second.m_unk_C - first.m_unk_C);
    float delta = static_cast<float>(time - first.m_unk_C);
    return glitch::core::vector3df(
        delta * (second.m_unk_0.X - first.m_unk_0.X) * factor + first.m_unk_0.X,
        delta * (second.m_unk_0.Y - first.m_unk_0.Y) * factor + first.m_unk_0.Y,
        delta * (second.m_unk_0.Z - first.m_unk_0.Z) * factor + first.m_unk_0.Z);
}

RemotePlayerComponent *MpPlayer::GetRemotePlayerComponent()
{
    CGameObject *gameObject = m_gameObject;
    if (gameObject) {
        return static_cast<RemotePlayerComponent *>(gameObject->GetComponent(0x22));
    }
    return 0;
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
