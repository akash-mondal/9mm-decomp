#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

bool HideMessages(lua_State *state)
{
    CLevel::GetLevel()->HideMessages();
    return 0;
}
