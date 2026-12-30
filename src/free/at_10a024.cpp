#include "functions.h"
#include "globals.h"

extern "C" int lua_tointeger(lua_State *, int);
extern "C" int lua_yield(lua_State *, int);
extern "C" void lua_pushinteger(lua_State *, int);

int Wait(lua_State *state)
{
    int number = 0;
    if (!CheckIfInCinematicSkipMode()) {
        unsigned int number2 = lua_tointeger(state, 1);
        lua_pushinteger(state, 2);
        lua_pushinteger(state, number2);
        number = lua_yield(state, 2);
    }
    return number;
}
