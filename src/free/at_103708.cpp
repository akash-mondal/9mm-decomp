#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

extern "C" void lua_pushinteger(lua_State *, int);

bool GetCurrentPostEffect(lua_State *state)
{
    lua_pushinteger(state, CLevel::GetLevel()->m_unk_17C);
    return 1;
}
