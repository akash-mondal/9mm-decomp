#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/CWayPointObject.h"
#include "game/CGameObject.h"
#include "game/CRollingBarrelComponent.h"
#include "game/CDoorComponent.h"
#include "game/Application.h"
#include "game/PlayerComponent.h"
#include "game/CHighwayComponent.h"
#include "game/QuickTapMinigame.h"

int ResetFog(lua_State *state)
{
    CLevel::GetLevel()->ResetFog();
    return 0;
}

extern "C" int lua_tointeger(lua_State *, int);
extern "C" int lua_toboolean(lua_State *, int);
extern "C" int lua_yield(lua_State *, int);
extern "C" void lua_pushinteger(lua_State *, int);
extern "C" void lua_pushstring(lua_State *, const char *);

int SetFirstWaypoint(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    if (number >= 0) {
        CLevel *object = CLevel::GetLevel();
        CWayPointObject *wayPointObject = object->GetZonesManager()->FindWayPoint(number);
        CLevel::GetLevel()->SetFirstWaypoint(wayPointObject);
    }
    return 0;
}

int EnableMinigame(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->EnableMinigame(number != 0);
    return 0;
}

int StartRollingBarrel(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CRollingBarrelComponent *rollingBarrelComponent = static_cast<CRollingBarrelComponent *>(object->GetComponent(0x3d));
    if (rollingBarrelComponent) {
        rollingBarrelComponent->StartRolling();
    }
    return 0;
}

int WaitDogFight(lua_State *state)
{
    lua_pushinteger(state, 4);
    lua_pushstring(state, "DogFightEnd");
    lua_yield(state, 2);
}

extern "C" const char *lua_tolstring(lua_State *, int, unsigned int *);

int SetFogDistance(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CLevel::GetLevel()->SetFogDistance(static_cast<float>(number), static_cast<float>(number2));
    return 0;
}

int SetObjective(lua_State *state)
{
    char *text = lua_tolstring(state, 1, 0);
    Application *application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_4C;
    int number = Application::GetInstance()->m_unk_44->GetStringIdFromName(text);
    CLevel::GetLevel()->m_unk_5C = number;
    Application *application2 = Application::GetInstance();
    application2->m_unk_44 = application2->m_unk_48;
    return 0;
}

int DoorLock(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CDoorComponent *doorComponent = static_cast<CDoorComponent *>(object->GetComponent(0x2b));
    if (doorComponent) {
        doorComponent->SetLocked(number2 != 0);
    }
    return 0;
}

extern "C" int lua_gettop(lua_State *);

int SetSpecialJumpState(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = 1;
    if (lua_gettop(state) >= 2) {
        number2 = lua_tointeger(state, 2);
    }
    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
    playerComponent->m_unk_464 = number;
    playerComponent->m_unk_468 = number2 != 0;
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SetState(9);
    return 0;
}

int WaitForHighwaySign(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (object) {
        CHighwayComponent *highwayComponent = static_cast<CHighwayComponent *>(object->GetComponent(10));
        if (highwayComponent) {
            highwayComponent->WaitForSign(number2);
            lua_pushinteger(state, 4);
            lua_pushstring(state, "HighwaySign");
        }
    }
    lua_yield(state, 2);
}

int RunQuickTapMinigame(lua_State *state)
{
    int number = lua_tointeger(state, 3);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_toboolean(state, 1);
    if (!QuickTapMinigame::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/QuickTapMinigame.h");
    }
    QuickTapMinigame::Singleton->StartGame(number3 != 0, number2, number);
    lua_pushinteger(state, 4);
    lua_pushstring(state, "MinigameEnd");
    lua_yield(state, 2);
}

int RotateHeadTo(lua_State *state)
{
    CGameObject *gameObject;
    int number = lua_tointeger(state, 1), v2 = lua_tointeger(state, 2);
    CGameObject *gameObject2 = CLevel::GetLevel()->FindObject(number);
    if (0 != gameObject2 && gameObject2->m_animationComponent) {
        if (v2 == 0) gameObject = CLevel::GetLevel()->GetPlayer(); else {
            gameObject = CLevel::GetLevel()->FindObject((int)v2);
        }
        gameObject2->m_animationComponent->RotateHeadTo(gameObject);
    }
    return 0;
}
