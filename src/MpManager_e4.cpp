#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"

void MpManager::MP_GetNumberOfPlayersPerTeam(int &value, int &value2)
{
    value = 0;
    int number;
    value2 = 0;
    if (m_unk_C == 2) {
        int i = 0;
        for (; i != 0xc; i++) {
            if (MP_GetPlayerDetailsForPlayerId(i)[0x15] != 0xff) {
                number = m_unk_4510[i]->m_unk_18;
                if ((((int)(number != 1)) != 0) == 0) value += 1; else {
                    if ((number) == 2) value2 = value2 + 1;
                }
            }
        }
    }
}
