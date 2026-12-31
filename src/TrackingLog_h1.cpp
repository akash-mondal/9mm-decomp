// TrackingLog_h1.cpp
#include "game/TrackingLog.h"
#include "game/Application.h"

extern char *g_0052aac0;

void SendPOST(char *, char *);
bool Is1024x768Res();
extern "C" unsigned int GetDeviceUDID();

static inline std::string UrlEncode(const std::string &text)
{
    std::string encoded("");
    const int length = text.length();
    for (int i = 0; i < length; ++i) {
        if ((text[i] >= '0' && text[i] <= '9') || (text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= 'a' && text[i] <= 'z')
            || text[i] == '!' || text[i] == '~' || text[i] == '*' || text[i] == '(' || text[i] == ')' || text[i] == '\''
            || text[i] == '&' || text[i] == '?' || text[i] == '=') {
            encoded.append(&text[i], 1);
        } else {
            char hex[16];
            sprintf(hex, "%%%x", text[i]);
            encoded.append(hex);
        }
    }
    return encoded;
}

void TrackingLog::SendData()
{
    if (m_unk_4 == 0)
        return;

    for (int i = 1; i < 5; ++i) {
        if (m_entries[i].m_0 == 0 && m_unk_8 - time(0) <= 0xa8bf)
            return;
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

    m_unk_0.append(UrlEncode(data));
    SendPOST(g_0052aac0, (char *)m_unk_0.c_str());
}
