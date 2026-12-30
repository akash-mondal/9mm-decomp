// TrackingLog_m1.cpp
#include "game/TrackingLog.h"

extern int ITEM_NAME_IDS[] __asm("__ZN12_GLOBAL__N_113ITEM_NAME_IDSE");
extern int MPMAP_NAME[] __asm("__ZN12_GLOBAL__N_1L10MPMAP_NAMEE");
extern int MPMODE_NAME[] __asm("__ZN12_GLOBAL__N_1L11MPMODE_NAMEE");
extern int ACHIEVEMENT_IDS[] __asm("__ZN12_GLOBAL__N_1L15ACHIEVEMENT_IDSE");

static inline bool IsResponseCode(const char *response, const char *code)
{
    return response[0] == code[0] && response[1] == code[1] &&
           response[2] == code[2] && response[3] == code[3];
}

void TrackingLog::AddEntry(int event, int value1, int mapName, int gameMode,
                           int value5, int value6, int value7, int item1,
                           int achievement, int item2, int item3, int item4,
                           int value13)
{
    if (m_unk_DAC4 >= 1000)
        return;

    m_entries[m_unk_DAC4].m_0 = event;
    m_entries[m_unk_DAC4].m_4 = time(0);
    m_entries[m_unk_DAC4].m_8 = value1;
    m_entries[m_unk_DAC4].m_C = mapName;
    m_entries[m_unk_DAC4].m_10 = gameMode;
    m_entries[m_unk_DAC4].m_14 = value5;
    m_entries[m_unk_DAC4].m_18 = value6;
    m_entries[m_unk_DAC4].m_1C = value7;
    m_entries[m_unk_DAC4].m_20 = item1;
    m_entries[m_unk_DAC4].m_24 = achievement;
    m_entries[m_unk_DAC4].m_28 = item2;
    m_entries[m_unk_DAC4].m_2C = item3;
    m_entries[m_unk_DAC4].m_30 = item4;
    m_entries[m_unk_DAC4].m_34 = value13;

    if (value1 >= 0)
        m_entries[m_unk_DAC4].m_8 += 0x7a9;
    if (mapName >= 0)
        m_entries[m_unk_DAC4].m_C = MPMAP_NAME[m_entries[m_unk_DAC4].m_C];
    if (gameMode >= 0)
        m_entries[m_unk_DAC4].m_10 = MPMODE_NAME[m_entries[m_unk_DAC4].m_10];
    if (value6 >= 0)
        m_entries[m_unk_DAC4].m_18 += 0x7df;
    if (value7 >= 0)
        m_entries[m_unk_DAC4].m_1C += 0x828;
    if (item1 >= 0)
        m_entries[m_unk_DAC4].m_20 = ITEM_NAME_IDS[m_entries[m_unk_DAC4].m_20];
    if (achievement >= 0)
        m_entries[m_unk_DAC4].m_24 = ACHIEVEMENT_IDS[m_entries[m_unk_DAC4].m_24];
    if (item2 >= 0)
        m_entries[m_unk_DAC4].m_28 = ITEM_NAME_IDS[m_entries[m_unk_DAC4].m_28];
    if (item3 >= 0)
        m_entries[m_unk_DAC4].m_2C = ITEM_NAME_IDS[m_entries[m_unk_DAC4].m_2C];

    m_unk_DAC4++;
}

void TrackingLog::TrackingLogCallback(char *response)
{
    if (IsResponseCode(response, "200")) {
        if (Singleton[0] == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x43,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.h");
        }

        TrackingLog* log = Singleton[0];
        int pending = log->m_unk_DAC8;
        if (pending > 0) {
            memmove(log->m_entries, log->m_entries + pending,
                    (1000 - pending) * sizeof(TrackingLogEntry));
            memset(log->m_entries + (999 - pending), 0,
                   pending * sizeof(TrackingLogEntry));
            pending = log->m_unk_DAC8;
        }

        log->m_unk_DAC4 -= pending;
        log->m_unk_DAC8 = 0;
        log->SaveLog();
        m_szRecievedResponse[0] = 's';
        m_szRecievedResponse[1] = 'e';
        m_szRecievedResponse[2] = 'n';
        m_szRecievedResponse[3] = 't';
        m_szRecievedResponse[4] = 0;
        return;
    }

    if (IsResponseCode(response, "408") || IsResponseCode(response, "409") ||
        IsResponseCode(response, "410") || IsResponseCode(response, "411") ||
        IsResponseCode(response, "412") || IsResponseCode(response, "413") ||
        IsResponseCode(response, "414") || IsResponseCode(response, "415") ||
        IsResponseCode(response, "500") || IsResponseCode(response, "501") ||
        IsResponseCode(response, "502")) {
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
        return;
    }

    m_szRecievedResponse[0] = 'R';
    m_szRecievedResponse[1] = 'e';
    m_szRecievedResponse[2] = 's';
    m_szRecievedResponse[3] = 'p';
    m_szRecievedResponse[4] = ':';
    m_szRecievedResponse[5] = ' ';
    m_szRecievedResponse[6] = 'n';
    m_szRecievedResponse[7] = 'i';
    m_szRecievedResponse[8] = 'm';
    m_szRecievedResponse[9] = 'i';
    m_szRecievedResponse[10] = 'c';
    m_szRecievedResponse[11] = 0;
}
