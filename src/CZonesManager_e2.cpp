#include "game/CZonesManager.h"
#include "game/CGameObject.h"
#include "functions.h"
#include "globals.h"

void CZonesManager::AddGlobalObject(CGameObject *gameObject)
{
    m_unk_3C.push_back(gameObject);
}
