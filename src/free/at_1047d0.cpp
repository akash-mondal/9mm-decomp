#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "game/CMotionComponent.h"

bool HideMessages(lua_State *state)
{
    CLevel::GetLevel()->HideMessages();
    return 0;
}

void ShowObject(lua_State *state)
{
    Enable(state);
}

void HideObject(lua_State *state)
{
    Disable(state);
}

extern "C" int lua_tointeger(lua_State *, int);

bool ForceMCToAim(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->RequestAiming(number);
    return 0;
}

bool GiveUp(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (gameObject) {
        gameObject->GiveUp();
    }
    return 0;
}

bool UnpauseObjectMotion(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->UnpauseMotion();
    }
    return 0;
}

bool PauseObjectRotation(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->PauseRotation();
    }
    return 0;
}

bool UnpauseObjectRotation(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->UnpauseRotation();
    }
    return 0;
}

bool ResetPlayerCamera(lua_State *state)
{
    g_sceneManager->switchToNormalCamera();
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SetAimYawOffset(0.0f);
    CLevel *level = CLevel::GetLevel();
    level->GetPlayerComponent()->SetAimPitch(0.0f);
    return 0;
}

bool Enable(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObjectInRooms(number);
    if (gameObject) {
        gameObject->Enable(1);
    }
    return 0;
}

bool Disable(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObjectInRooms(number);
    if (gameObject) {
        gameObject->Enable(0);
    }
    return 0;
}

extern "C" int lua_toboolean(lua_State *, int);

bool EnableSkybox(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CLevel::GetLevel()->EnableSkybox(number, number2 != 0);
    return 0;
}
