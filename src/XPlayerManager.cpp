#include "game/XPlayerManager.h"
#include "game/GLXPlayerSereverConfig.h"
#include "functions.h"
#include "globals.h"

const char *XPlayerManager::GetGameLatestVersion()
{
    return GLXPlayerSereverConfig::GetGameLatestVersion();
}

const char *XPlayerManager::GetGameMinVersion()
{
    return GLXPlayerSereverConfig::GetGameMinVersion();
}
