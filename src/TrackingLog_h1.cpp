// TrackingLog_h1.cpp
#include "game/TrackingLog.h"
#include "game/Application.h"

extern char *g_0052aac0;

void SendPOST(char *, char *);
bool Is1024x768Res();
extern "C" unsigned int GetDeviceUDID();

namespace {

void AppendEntry(char *buffer, glitch::core::stringc &data, const char *format, int index, int value)
{
    sprintf(buffer, format, index, value);
    data.append(buffer);
}

}

void TrackingLog::SendData()
{
    if (m_unk_4 == 0)
        return;

    for (const TrackingLogEntry *entry = m_entries + 1; entry != m_entries + 5; ++entry) {
        if (entry->m_0 == 0 && m_unk_8 - time(0) <= 0xa8bf)
            return;
    }

    static unsigned int UDID;

    glitch::core::stringc data("");
    char buffer[1024];
    char version[16];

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

        Application::GetInstance()->GetVersion(version);
        sprintf(buffer, "&events[%i][data][ver]=%s", i, version);
        data.append(buffer);

        switch (entry.m_0) {
        case 0x79d:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_8);
            AppendEntry(buffer, data, "&events[%i][data][details2]=%i", i, entry.m_18);
            AppendEntry(buffer, data, "&events[%i][data][details4]=%i", i, entry.m_14);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0x79e:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_C);
            AppendEntry(buffer, data, "&events[%i][data][details2]=%i", i, entry.m_18);
            AppendEntry(buffer, data, "&events[%i][data][details3]=%i", i, entry.m_10);
            AppendEntry(buffer, data, "&events[%i][data][details4]=%i", i, entry.m_14);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0x79f:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_8);
            AppendEntry(buffer, data, "&events[%i][data][details2]=%i", i, entry.m_18);
            break;
        case 0x7a0:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_8);
            AppendEntry(buffer, data, "&events[%i][data][details2]=%i", i, entry.m_18);
            break;
        case 0x7a1:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_1C);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0x7a2:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_20);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0x7a3:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_24);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0x7a4:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_28);
            break;
        case 0x7a5:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_2C);
            break;
        case 0x7a6:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_28);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0x7a7:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_2C);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0xa34:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_8);
            AppendEntry(buffer, data, "&events[%i][data][details2]=%i", i, entry.m_18);
            AppendEntry(buffer, data, "&events[%i][data][details4]=%i", i, entry.m_14);
            AppendEntry(buffer, data, "&events[%i][data][details5]=%i", i, entry.m_34);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        case 0xa35:
            AppendEntry(buffer, data, "&events[%i][data][details1]=%i", i, entry.m_C);
            AppendEntry(buffer, data, "&events[%i][data][details2]=%i", i, entry.m_18);
            AppendEntry(buffer, data, "&events[%i][data][details3]=%i", i, entry.m_10);
            AppendEntry(buffer, data, "&events[%i][data][details4]=%i", i, entry.m_14);
            AppendEntry(buffer, data, "&events[%i][data][details5]=%i", i, entry.m_34);
            AppendEntry(buffer, data, "&events[%i][data][cash]=%i", i, entry.m_30);
            break;
        default:
            break;
        }
    }

    m_unk_0.clear();

    glitch::core::stringc encoded;

    for (int i = 0; i < data.size(); ++i) {
        const char c = data[i];
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
            || c == '!' || c == '~' || c == '*' || c == '(' || c == ')' || c == '\''
            || c == '&' || c == '?' || c == '=') {
            encoded.append(data.c_str() + i, 1);
        } else {
            sprintf(version, "%%%x", c);
            encoded.append(version);
        }
    }

    m_unk_0.append(encoded);
    SendPOST(g_0052aac0, (char *)m_unk_0.c_str());
}
