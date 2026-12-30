#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/SoundStateManager.h"
#include "game/CGameSettings.h"
#include "game/CGameObject.h"
#include "game/CPlayerBaseComponent.h"

extern "C" void lua_pushboolean(lua_State *, int);

bool EnemyShotsWereFired(lua_State *state)
{
    lua_pushboolean(state, CLevel::GetLevel()->m_unk_1F4);
    return 1;
}

bool DebugVersion(lua_State *state)
{
    lua_pushboolean(state, 0);
    return 1;
}

bool ActionStateIsOn(lua_State *state)
{
    lua_pushboolean(state, SoundStateManager::GetInstance()->m_unk_0);
    return 1;
}

bool HideFingerSlideTrace(lua_State *state)
{
    CLevel::GetLevel()->HideFingerSlideTrace();
    return 0;
}

extern "C" int lua_toboolean(lua_State *, int);

bool ForceWalkAnim(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->ForceAnimWalk(number != 0);
    return 0;
}

bool CheckMcVisibility(lua_State *state)
{
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    bool ok = gameSettings->m_unk_4;
    lua_pushboolean(state, ok);
    return ok;
}

extern "C" const char *lua_tolstring(lua_State *, int, unsigned int *);
extern "C" int lua_tointeger(lua_State *, int);

bool SetRimlightTexture(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    char *text = lua_tolstring(state, 2, 0);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (object) {
        SetRimlightTexture(object->GetSceneNode(), text);
    }
    return 0;
}

bool StartFootsteps(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_tointeger(state, 3);
    CLevel *object = CLevel::GetLevel();
    static_cast<CPlayerBaseComponent *>(object->GetPlayerBaseComponent())->StartFootsteps(number, number2, number3);
    return 0;
}
