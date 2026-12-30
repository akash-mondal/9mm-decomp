#include "game/XPlayerManager.h"
#include "game/GLXPlayerSereverConfig.h"
#include "functions.h"
#include "globals.h"

int XPlayerManager::GetGameVersion()
{
    return reinterpret_cast<int>(GLXPlayerSereverConfig::GetGameVersion());
}
