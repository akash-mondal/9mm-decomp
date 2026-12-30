#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"
#include "game/Comms.h"

void MpManager::MP_ResumeMusic()
{
    m_unk_40 = 3;
}

const char *MpManager::MP_GetOutroMusic() const
{
    return *reinterpret_cast<char **>(m_unk_8 * 0x28 + 0x51e8c4);
}

int MpManager::MP_GetPlayerLevel(int value) const
{
    int i = 1;
    while (*reinterpret_cast<int *>(i * 4 + 0x47527c) <= value) {
        i += 1;
        if (i == 0x48) {
            return 0x48;
        }
    }
    return i;
}

bool MpManager::IsOnline() const
{
    return m_unk_0 == 1;
}

bool MpManager::IsWiFi() const
{
    return m_unk_0 == 2;
}

bool MpManager::IsTeamGame() const
{
    return m_unk_C == 2;
}

bool MpManager::IsBluetooth() const
{
    return m_unk_0 == 3;
}

Comms *MpManager::GetComms()
{
    return m_comms;
}

bool MpManager::IsMultiplayerGame() const
{
    return m_comms != 0;
}

void MpManager::MP_AddReloadWeaponMessage(int value)
{
    m_unk_3504->addByte(0x1e);
    m_unk_3504->addByte(value);
}

void MpManager::MP_AddChangeWeaponMessage(int value)
{
    m_unk_3504->addByte(0x1f);
    m_unk_3504->addByte(value);
}

void MpManager::MP_AddStartMatchMessage(bool enabled)
{
    m_unk_3504->addByte(0x25);
    m_unk_3504->addByte(enabled);
}

bool MpManager::MP_MatchStarted()
{
    return !m_unk_36 ? m_unk_38 <= 999 : 0;
}
