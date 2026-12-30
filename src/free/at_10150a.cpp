#include "game/CLevel.h"
#include "game/SoundStateManager.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"

extern "C" int lua_tointeger(lua_State *, int);
extern "C" int lua_toboolean(lua_State *, int);

bool SetMaxSpawnedEnemies(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->m_unk_254 = number;
    return 0;
}

bool EnableDeathCam(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel::GetLevel()->m_unk_16A = number != 0;
    return 0;
}

bool SetActionMusicState(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    SoundStateManager::GetInstance()->EnableActionState(number != 0);
    return 0;
}

bool SetTergetableForPlayer(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (object) {
        object->GetComponent(0x11);
    }
    return 0;
}

bool SetShootTarget(lua_State *state)
{
    CGameObject *gameObject;
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CGameObject *gameObject2 = CLevel::GetLevel()->FindObject(number);
    if (gameObject2 != 0 && gameObject2->m_awarenessComponent) {
        if (number2) {
            gameObject = CLevel::GetLevel()->FindObject(number2);
        } else {
            gameObject = 0;
        }
        reinterpret_cast<CGameObject **>(gameObject2->m_awarenessComponent)[0x1f] = gameObject;
    }
    return 0;
}
