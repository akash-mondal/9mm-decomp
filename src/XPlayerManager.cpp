#include "game/XPlayerManager.h"
#include "game/GLXPlayerSereverConfig.h"
#include "functions.h"
#include "globals.h"
#include "game/CServerConfig.h"

int XPlayerManager::GetGameVersion()
{
    return reinterpret_cast<int>(GLXPlayerSereverConfig::GetGameVersion());
}

bool XPlayerManager::IsLessThanMinVersion()
{
    CServerConfig *serverConfig = m_serverConfig;
    if (serverConfig != 0 && !serverConfig->m_unk_4) {
        return serverConfig->m_unk_C == 0x65;
    }
    return 0;
}
