#include "game/GS_Loading.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameSettings.h"

bool GS_Loading::isKindOf(int value)
{
    return value == 7;
}

void GS_Loading::Resume()
{
}

void GS_Loading::Release()
{
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    gameSettings->m_unk_10 = 0;
    g_device->m_nullDriver->removeUnused();
}
