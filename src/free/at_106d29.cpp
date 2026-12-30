#include "game/CGameSettings.h"
#include "functions.h"
#include "globals.h"
#include "game/CMinigameControls.h"
#include "game/CBulletTime.h"

extern "C" void lua_pushboolean(lua_State *, int);

bool IsGyroOn(lua_State *state)
{
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    lua_pushboolean(state, gameSettings->m_unk_60);
    return 1;
}

extern "C" int lua_tointeger(lua_State *, int);
extern "C" int lua_toboolean(lua_State *, int);

bool SetInterrogationProgress(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    (*minigameControls)->setProgress(number, number2);
    return 0;
}

bool SetSlowMotion(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CBulletTime **bulletTime = static_cast<CBulletTime **>(&CBulletTime::Singleton);
    if (number) {
        if (!CBulletTime::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
        }
        (*bulletTime)->Activate(1);
        return 0;
    }
    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    (*bulletTime)->Deactivate();
    return 0;
}

extern "C" const char *lua_tolstring(lua_State *, int, unsigned int *);
extern "C" int lua_gettop(lua_State *);
extern "C" int lua_yield(lua_State *, int);
extern "C" void lua_pushinteger(lua_State *, int);
extern "C" void lua_pushstring(lua_State *, const char *);

bool StartInterrogation(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_tointeger(state, 3);
    int number4 = lua_tointeger(state, 4);
    int number5 = lua_tointeger(state, 5);
    int number6 = lua_tointeger(state, 6);
    int number7 = lua_tointeger(state, 7);
    char *text = "MINIGAME";
    if (lua_gettop(state) >= 8) {
        text = lua_tolstring(state, 8, 0);
    }
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    (*minigameControls)->startWords(number, number2, number3, number4, number5, number6, number7, text);
    return 0;
}

void MinigameButton(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_gettop(state);
    int number4 = -1;
    if (number3 >= 3) {
        number4 = lua_tointeger(state, 3);
    }
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    (*minigameControls)->startButton(number, number2, number4);
    lua_pushinteger(state, 4);
    lua_pushstring(state, "MinigameEnd");
    lua_yield(state, 2);
}
