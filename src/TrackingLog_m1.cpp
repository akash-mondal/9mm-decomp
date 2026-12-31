// TrackingLog_m1.cpp
#include "game/TrackingLog.h"

namespace {
const int MPMAP_NAME[] = { 0x7b8, 0x7b5, 0x7b7, 0x7b6 };
const int MPMODE_NAME[] = { 0x0, 0x865, 0x7b9, 0x866 };
const int ITEM_NAME_IDS[] = { 0x83d, 0x83d, 0x83e, 0x83e, 0x83f, 0x83f, 0x82d, 0x82d, 0x82e, 0x82e, 0x82f, 0x82f, 0x830, 0x830, 0x83c, 0x83c, 0x831, 0x831, 0x832, 0x832, 0x833, 0x833, 0x834, 0x834, 0x835, 0x836, 0x837, 0x838, 0x839, 0x83a, 0x83b, 0x0, 0x846, 0x840, 0x843, 0x842, 0x844, 0x841, 0x845, 0x864, 0x847, 0x848, 0x84b, 0x84a, 0x849, 0x84e, 0x84d, 0x860, 0x861, 0x862, 0x84f, 0x84c, 0x863, 0x850, 0x851, 0x852, 0x853, 0x854, 0x855, 0x856, 0x857, 0x858, 0x859, 0x85a, 0x85b, 0x85c, 0x85d, 0x85e, 0x85f };
const int ACHIEVEMENT_IDS[] = { 0x7ba, 0x7bb, 0x7bc, 0x7bd, 0x7be, 0x7bf, 0x7c0, 0x7c1, 0x7c2, 0x7c3, 0x7c4, 0x7c5, 0x7c6, 0x7c7, 0x7c8, 0x7c9, 0x7ca, 0x7cb, 0x7cc, 0x7cd, 0x7ce, 0x7cf, 0x7d0, 0x7d1, 0x7d2, 0x7d3, 0x7d4, 0x7d5, 0x7d6, 0x7d7, 0x7d8, 0x7d9, 0x7da, 0x7db, 0x7dc, 0x7dd, 0x7de, 0x7df };
}

TrackingLog *TrackingLog::Singleton[2] = { 0, 0 };
unsigned char TrackingLog::m_szRecievedResponse[32] = { 0 };

static inline bool IsResponseCode(const char *response, const char *code)
{
    return strcmp(response, code) == 0;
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
            memset(log->m_entries + (999 - log->m_unk_DAC8), 0,
                   log->m_unk_DAC8 * sizeof(TrackingLogEntry));
            pending = log->m_unk_DAC8;
        }

        log->m_unk_DAC4 -= pending;
        log->m_unk_DAC8 = 0;
        log->SaveLog();
        strcpy(reinterpret_cast<char *>(m_szRecievedResponse), "sent");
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

    strcpy(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: nimic");
}
