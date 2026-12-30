#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"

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
