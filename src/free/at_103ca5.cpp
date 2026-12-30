#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/CDoorComponent.h"

extern "C" int lua_tointeger(lua_State *, int);

bool StartPostEffect(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->StartPostEffect(number);
    return 0;
}

bool StopPostEffect(lua_State *state)
{
    CLevel::GetLevel()->StopPostEffect(1, -1);
    return 0;
}

bool SwitchToBeretta(lua_State *state)
{
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SwitchToWeapon(1, 1);
    return 0;
}

bool DettachObject(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (gameObject) {
        gameObject->DetachFromObject();
    }
    return 0;
}

extern "C" int lua_toboolean(lua_State *, int);

bool DoorEnable(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CDoorComponent *doorComponent = static_cast<CDoorComponent *>(object->GetComponent(0x2b));
    if (doorComponent) {
        doorComponent->SetEnabled(number2 != 0);
    }
    return 0;
}

bool DoorAutoClose(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CDoorComponent *doorComponent = static_cast<CDoorComponent *>(object->GetComponent(0x2b));
    if (doorComponent) {
        doorComponent->SetAutoClosed(number2 != 0);
    }
    return 0;
}

bool SwitchToWeapon(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SwitchToWeapon(number, number2 != 0);
    return 0;
}

extern "C" const char *lua_tolstring(lua_State *, int, unsigned int *);
extern "C" int lua_gettop(lua_State *);

bool AttachObject(lua_State *state)
{
    CGameObject *gameObject;
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_gettop(state);
    char *text = 0;
    if (number3 >= 3) {
        text = lua_tolstring(state, 3, 0);
    }
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (number2) {
        gameObject = CLevel::GetLevel()->FindObject(number2);
    } else {
        gameObject = CLevel::GetLevel()->GetPlayer();
    }
    if (object != 0 && gameObject != 0) {
        object->AttachToObject(gameObject, text);
    }
    return 0;
}
