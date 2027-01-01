#include "glitch/ps/PSConstants.h"
// TrackingLog.cpp
#include "game/TrackingLog.h"
#include "game/Application.h"
#include "glitch/IDevice.h"
#include "glitch/io/CWriteFile.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"

extern glitch::IDevice *g_device;

void SendPOST(char *, char *);
bool Is1024x768Res();
extern "C" unsigned int GetDeviceUDID();

namespace {
static const char *TRACKING_LOG_FILE = "tracklog.sav";
static char *POST_URL = (char *)"http://ets.gameloft.com/";
const int MPMAP_NAME[] = { 0x7b8, 0x7b5, 0x7b7, 0x7b6 };
const int MPMODE_NAME[] = { 0x0, 0x865, 0x7b9, 0x866 };
const int ITEM_NAME_IDS[] = { 0x83d, 0x83d, 0x83e, 0x83e, 0x83f, 0x83f, 0x82d, 0x82d, 0x82e, 0x82e, 0x82f, 0x82f, 0x830, 0x830, 0x83c, 0x83c, 0x831, 0x831, 0x832, 0x832, 0x833, 0x833, 0x834, 0x834, 0x835, 0x836, 0x837, 0x838, 0x839, 0x83a, 0x83b, 0x0, 0x846, 0x840, 0x843, 0x842, 0x844, 0x841, 0x845, 0x864, 0x847, 0x848, 0x84b, 0x84a, 0x849, 0x84e, 0x84d, 0x860, 0x861, 0x862, 0x84f, 0x84c, 0x863, 0x850, 0x851, 0x852, 0x853, 0x854, 0x855, 0x856, 0x857, 0x858, 0x859, 0x85a, 0x85b, 0x85c, 0x85d, 0x85e, 0x85f };
const int ACHIEVEMENT_IDS[] = { 0x7ba, 0x7bb, 0x7bc, 0x7bd, 0x7be, 0x7bf, 0x7c0, 0x7c1, 0x7c2, 0x7c3, 0x7c4, 0x7c5, 0x7c6, 0x7c7, 0x7c8, 0x7c9, 0x7ca, 0x7cb, 0x7cc, 0x7cd, 0x7ce, 0x7cf, 0x7d0, 0x7d1, 0x7d2, 0x7d3, 0x7d4, 0x7d5, 0x7d6, 0x7d7, 0x7d8, 0x7d9, 0x7da, 0x7db, 0x7dc, 0x7dd, 0x7de, 0x7df };
}

TrackingLog *TrackingLog::Singleton[2] = { 0, 0 };
unsigned char TrackingLog::m_szRecievedResponse[32] = { 0 };


void TrackingLog::LoadLog()
{
    glitch::core::stringc logName(TRACKING_LOG_FILE);
    glitch::io::IReadFile *file = g_device->m_fileSystem.get()->createAndOpenFile(logName.c_str());
    if (file) {
        int size;
        file->read(&size, 4);
        if (size == 0x38) {
            file->read(&m_unk_DAC4, 4);
            file->read(m_entries, m_unk_DAC4 * 0x38);
        }
        file->drop();
    }
}

void TrackingLog::SaveLog()
{
    glitch::core::stringc logName(TRACKING_LOG_FILE);
    glitch::io::IWriteFile *file = g_device->m_fileSystem.get()->createAndWriteFile(logName.c_str(), false);
    if (file) {
        int size = 0x38;
        file->write(&size, 4);
        file->write(&m_unk_DAC4, 4);
        file->write(m_entries, m_unk_DAC4 * 0x38);
        file->flush();
        file->drop();
    }
}

void TrackingLog::TrackingLogCallback(char *response)
{
    if (strcmp(response, "200") == 0) {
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

    if (strcmp(response, "408") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "409") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "410") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "411") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "412") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "413") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "414") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "415") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "500") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "501") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else if (strcmp(response, "502") == 0)
        sprintf(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: %s", response);
    else
        strcpy(reinterpret_cast<char *>(m_szRecievedResponse), "Resp: nimic");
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

TrackingLog::TrackingLog()
{
    if (Singleton[0] != 0) {
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0xfd,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.cpp");
    }

    Singleton[0] = this;
    m_szRecievedResponse[0] = 0;
    m_unk_DAC8 = 0;
    memset(m_entries, 0, 0xdac0);
    m_unk_DAC4 = 0;
}


namespace {

std::string EncodeForUrl(const std::string &text)
{
    std::string encoded("");
    const int length = text.length();
    for (int i = 0; i < length; ++i) {
        if ((text[i] >= '0' && text[i] <= '9') || (text[i] >= 'A' && text[i] <= 'Z')
            || (text[i] >= 'a' && text[i] <= 'z') || text[i] == '~' || text[i] == '!' || text[i] == '*'
            || text[i] == '(' || text[i] == ')' || text[i] == '\'' || text[i] == '&' || text[i] == '?'
            || text[i] == '=') {
            encoded.append(&text[i], 1);
        } else {
            char escaped[16];
            sprintf(escaped, "%%%x", text[i]);
            encoded.append(escaped);
        }
    }
    return encoded;
}

}

void TrackingLog::SendData()
{
    if (m_entries[0].m_0 == 0)
        return;

    const TrackingLogEntry *entry = m_entries;
    for (int i = 1; i < 5; ++i) {
        if (entry[1].m_0 == 0) {
            const int now = time(0);
            if (m_entries[0].m_4 - now < 12 * 60 * 60)
                return;
        }
        ++entry;
    }

    static unsigned int UDID;

    std::string data("");
    char buffer[1024];

    sprintf(buffer, "ggid=%i", Is1024x768Res() ? 0x659a : 0x6a13);
    data.append(buffer);

    UDID = GetDeviceUDID();
    sprintf(buffer, "&udid=%s", UDID);
    data.append(buffer);

    sprintf(buffer, "&ts=%li", time(0));
    data.append(buffer);

    m_unk_DAC8 = 0;
    for (int i = 0; i < 100; ++i) {
        TrackingLogEntry &entry = m_entries[i];
        if (entry.m_0 == 0)
            break;

        ++m_unk_DAC8;
        sprintf(buffer, "&events[%i][type]=%i", i, entry.m_0);
        data.append(buffer);
        sprintf(buffer, "&events[%i][ts]=%li", i, entry.m_4);
        data.append(buffer);


        sprintf(buffer, "&events[%i][token]=%li%04i", i, entry.m_4, entry.m_0 % 1000);
        data.append(buffer);

        char version[16];
        Application::GetInstance()->GetVersion(version);
        sprintf(buffer, "&events[%i][data][ver]=%s", i, version);
        data.append(buffer);

        switch (entry.m_0) {
        case 0x79d:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_8);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details2]=%i", i, entry.m_18);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details4]=%i", i, entry.m_14);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0x79e:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_C);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details2]=%i", i, entry.m_18);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details3]=%i", i, entry.m_10);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details4]=%i", i, entry.m_14);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0x79f:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_8);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details2]=%i", i, entry.m_18);
            data.append(buffer);
            break;
        case 0x7a0:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_C);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details2]=%i", i, entry.m_18);
            data.append(buffer);
            break;
        case 0x7a1:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_1C);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0x7a2:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_20);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0x7a3:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_24);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0x7a4:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_28);
            data.append(buffer);
            break;
        case 0x7a5:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_2C);
            data.append(buffer);
            break;
        case 0x7a6:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_28);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0x7a7:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_2C);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0xa34:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_8);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details2]=%i", i, entry.m_18);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details4]=%i", i, entry.m_14);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details5]=%i", i, entry.m_34);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        case 0xa35:
            sprintf(buffer, "&events[%i][data][details1]=%i", i, entry.m_C);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details2]=%i", i, entry.m_18);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details3]=%i", i, entry.m_10);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details4]=%i", i, entry.m_14);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][details5]=%i", i, entry.m_34);
            data.append(buffer);
            sprintf(buffer, "&events[%i][data][cash]=%i", i, entry.m_30);
            data.append(buffer);
            break;
        default:
            break;
        }
    }

    m_unk_0.clear();

    m_unk_0.append(EncodeForUrl(data));
    SendPOST(POST_URL, (char *)m_unk_0.c_str());
}
