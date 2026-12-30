#include "game/CLevel.h"
#include "game/CGameObject.h"
#include "game/CZone.h"
#include "functions.h"
#include "globals.h"
#include "game/IComponent.h"

CGameObject *CLevel::FindObjectInRoom(int value, CZone *zone)
{
    return zone->FindObject(value);
}

IComponent *CLevel::GetPlayerBaseComponent()
{
    CGameObject *gameObject = m_player;
    if (gameObject) {
        return gameObject->GetComponent(0x1d);
    }
    return 0;
}
