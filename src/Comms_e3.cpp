#include "game/Comms.h"
#include "functions.h"
#include "globals.h"
#include "game/MpManager.h"

void Comms::StartClient_BT()
{
    CommsLog(1, "Comms: StartClient_BT...\n");
    m_unk_8 = 2;
    m_unk_3C = 0;
    InitCommsForBTClient();
}

void Comms::ManageAttemptReconnect()
{
    int i = 0;
    while (i != 0x1e) {
        if (m_unk_D4[i] == 3) {
            int number = S_GetTime();
            if ((number - m_unk_5C[i]->m_unk_20) >= 0xe679) {
                CommsLog(1, "Comms: Remove player because he did not reconnect in time\n");
            }
        }
        i += 1;
    }
}

void Comms::CheckAndRemoveIdleDevices()
{
    MpManager **mpManager = static_cast<MpManager **>(&MpManager::Singleton);
    if (m_unk_4 == 3) {
        int i = 0;
        while (i != 0x1e) {
            if (m_unk_D4[i] == 2 && m_unk_240[i]) {
                int number = S_GetTime();
                if ((number - m_unk_240[i]) >= 0x7531) {
                    CommsLog(1, "Removed idle deviceId %d\n", i);
                    if (!*mpManager) {
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
                    }
                    (*mpManager)->MP_RemovePlayer(i);
                }
            }
            i += 1;
        }
    }
}
