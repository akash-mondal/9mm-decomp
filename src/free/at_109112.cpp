#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

extern "C" const char *lua_tolstring(lua_State *, int, unsigned int *);

bool ShowStatusMessage(lua_State *state)
{
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }
    char *text = lua_tolstring(state, 1, 0);
    if (text) {
        CLevel::GetLevel()->ShowStatusMessage(text);
    } else {
        printf("assert %s failed(%d) %s\n", "false", 0x567, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/ScriptFunctions.cpp");
    }
    return 0;
}
