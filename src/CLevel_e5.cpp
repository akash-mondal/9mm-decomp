#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

void CLevel::RunSpawnScript(int value)
{
    m_unk_394 = value;
}

bool CLevel::IsReloading()
{
    return m_isReloading;
}
