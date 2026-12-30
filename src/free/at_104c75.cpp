#include "game/CLevel.h"
#include "game/CGameObject.h"
#include "game/CMotionComponent.h"
#include "functions.h"
#include "globals.h"

extern "C" int lua_tointeger(lua_State *, int);

int StartFadeOut(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->StartFade(2, number);
    return 0;
}

int PauseObjectMotion(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->PauseMotion();
    }
    return 0;
}
