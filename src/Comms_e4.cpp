#include "game/Comms.h"
#include "functions.h"
#include "globals.h"
#include "game/Connection.h"

void Comms::StartServer_BT()
{
    CommsLog(1, "Comms: StartServer_BT...\n");
    m_unk_8 = 2;
    m_unk_3C = 1;
    InitCommsForBTServer();
}

bool Comms::StartClient_WiFi(bool enabled)
{
    int number;
    if (enabled) {
        CommsLog(1, "Comms: StartClient_WiFi %s\n", "local");
        number = 1;
    } else {
        CommsLog(1, "Comms: StartClient_WiFi %s\n", "online");
        number = 3;
    }
    m_unk_8 = number;
    m_unk_20 = 0xab27155;
    m_unk_38 = 0xb;
    m_unk_3C = 0;
    m_unk_4 = 1;
    InitDiscover_WiFi(0);
    m_unk_40 = S_GetTime();
    m_unk_44 = 0xf;
    return 1;
}

bool Comms::IsLocal()
{
    if (static_cast<unsigned int>(m_unk_8 - 1U) <= 1) {
        return 1;
    }
    if (m_unk_8) {
        return 0;
    }
    CommsLog(3, "Comms: Connection type invalid\n");
    if (!m_unk_14) {
        m_unk_14 = 0x10;
    }
    m_unk_10 = 0x10;
    int number = m_unk_18 + 1;
    m_unk_18 = number;
    CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 0x10, number);
    return 0;
}
