#include "game/MpPlayer.h"
#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"

int MpPlayer::GetPlayerLevel()
{
    MpManager **mpManager = static_cast<MpManager **>(&MpManager::Singleton);
    int number = m_unk_34;
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    }
    int number2 = (*mpManager)->MP_GetPlayerLevel(number);
    return number2;
}
