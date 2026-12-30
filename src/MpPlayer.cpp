#include "game/MpPlayer.h"
#include "game/CGameObject.h"
#include "game/PlayerPosition.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"
#include "game/IComponent.h"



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
    if (playerId == MpManager::Singleton->m_unk_4)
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
        (&MpManager::Singleton->m_unk_2C)[m_unk_18 - 1] += 1;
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
            return glitch::core::vector3df(current.m_unk_0, current.m_unk_4, current.m_unk_8);

        if (current.m_unk_C < time)
        {
            const PlayerPosition &previous = positions[i - 1];
            if (i == static_cast<int>(count) - 1)
            {
                float factor = 1.0f / static_cast<float>(current.m_unk_C - previous.m_unk_C);
                float delta = static_cast<float>(time - previous.m_unk_C);
                return glitch::core::vector3df(
                    delta * (current.m_unk_0 - previous.m_unk_0) * factor + previous.m_unk_0,
                    delta * (current.m_unk_4 - previous.m_unk_4) * factor + previous.m_unk_4,
                    delta * (current.m_unk_8 - previous.m_unk_8) * factor + previous.m_unk_8);
            }

            const PlayerPosition &next = positions[i + 1];
            float factor = 1.0f / static_cast<float>(next.m_unk_C - current.m_unk_C);
            float delta = static_cast<float>(time - current.m_unk_C);
            return glitch::core::vector3df(
                delta * (next.m_unk_0 - current.m_unk_0) * factor + current.m_unk_0,
                delta * (next.m_unk_4 - current.m_unk_4) * factor + current.m_unk_4,
                delta * (next.m_unk_8 - current.m_unk_8) * factor + current.m_unk_8);
        }
    }

    const PlayerPosition &first = positions[0];
    const PlayerPosition &second = positions[1];
    float factor = 1.0f / static_cast<float>(second.m_unk_C - first.m_unk_C);
    float delta = static_cast<float>(time - first.m_unk_C);
    return glitch::core::vector3df(
        delta * (second.m_unk_0 - first.m_unk_0) * factor + first.m_unk_0,
        delta * (second.m_unk_4 - first.m_unk_4) * factor + first.m_unk_4,
        delta * (second.m_unk_8 - first.m_unk_8) * factor + first.m_unk_8);
}

IComponent *MpPlayer::GetRemotePlayerComponent()
{
    CGameObject *gameObject = m_gameObject;
    if (gameObject) {
        return gameObject->GetComponent(0x22);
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
