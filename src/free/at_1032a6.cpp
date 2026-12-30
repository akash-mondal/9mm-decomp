#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

extern "C" void lua_pushboolean(lua_State *, int);

bool EnemyShotsWereFired(lua_State *state)
{
    lua_pushboolean(state, CLevel::GetLevel()->m_unk_1F4);
    return 1;
}
