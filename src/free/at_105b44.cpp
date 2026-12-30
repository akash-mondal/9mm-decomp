#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameCamera.h"
#include "game/CZonePortal.h"
#include "game/CZonesManager.h"
#include "game/CGameObject.h"
#include "game/CWayPointObject.h"

bool CameraSwitchToPlayer(lua_State *state)
{
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->m_gameCamera->SwitchToPlayerCamera();
    return 0;
}

extern "C" int lua_tointeger(lua_State *, int);

bool SetDrawDistance(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    float amount = static_cast<float>(number);
    if (!number) {
        amount = 5e+04f;
    }
    CGameCamera::ZFAR = amount;
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->m_gameCamera->SetDrawDistance();
    return 0;
}

bool SetMCHeadRotationTarget(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    if (number >= 1) {
        CLevel::GetLevel()->FindObject(number);
    }
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->m_playerAnimationComponent->SetHeadRotationTarget(0);
    return 0;
}

bool DisablePortal(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CZonesManager **zonesManager = static_cast<CZonesManager **>(&CZonesManager::Singleton);
    if (!CZonesManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    }
    CZonePortal *zonePortal = (*zonesManager)->FindPortal(number);
    if (zonePortal) {
        zonePortal->m_unk_C = 0;
    }
    return 0;
}

bool TeleportObjectToWaypoint(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    CLevel *level = CLevel::GetLevel();
    CWayPointObject *wayPointObject = level->GetZonesManager()->FindWayPoint(number2);
    if (object != 0 && wayPointObject != 0) {
        object->SetZone(0);
        object->SetPosition(wayPointObject->m_unk_C);
        object->ResetOldPosition();
        object->SetZone(wayPointObject->m_zone);
    }
    return 0;
}
