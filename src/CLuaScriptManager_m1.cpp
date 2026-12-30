#include "game/CLuaScriptManager.h"
#include "game/LuaThread.h"
#include "glitch/os/Timer.h"

typedef int (*lua_CFunction)(lua_State *);

extern void *LuaAllocator(void *ud, void *ptr, unsigned long osize, unsigned long nsize);
extern void RegisterScriptFunctions();
extern void RegisterEnums(lua_State *L);

extern "C" {
lua_State *lua_newstate(void *(*f)(void *, void *, unsigned long, unsigned long), void *ud);
void luaL_openlibs(lua_State *L);
lua_CFunction lua_atpanic(lua_State *L, lua_CFunction panicf);
void lua_getfield(lua_State *L, int idx, const char *k);
void lua_pushstring(lua_State *L, const char *s);
void lua_gettable(lua_State *L, int idx);
void lua_remove(lua_State *L, int idx);
void lua_pushnumber(lua_State *L, double n);
int lua_pcall(lua_State *L, int nargs, int nresults, int errfunc);
void lua_createtable(lua_State *L, int narr, int nrec);
void lua_setfield(lua_State *L, int idx, const char *k);
}

static const int LUA_GLOBALSINDEX = -10002;
static const int MAX_LUA_THREADS = 50;

CLuaScriptManager *CLuaScriptManager::Singleton = 0;

CLuaScriptManager::CLuaScriptManager()
{
    if (Singleton != 0) {
        std::printf("assert %s failed(%d) %s\n", "0 == Singleton", 72,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.cpp");
    }
    Singleton = this;

    m_lua_State = lua_newstate(LuaAllocator, 0);
    luaL_openlibs(m_lua_State);
    lua_atpanic(m_lua_State, reinterpret_cast<lua_CFunction>(funcPanic));

    lua_getfield(m_lua_State, LUA_GLOBALSINDEX, "math");
    lua_pushstring(m_lua_State, "randomseed");
    lua_gettable(m_lua_State, -2);
    lua_remove(m_lua_State, -2);
    double seed = static_cast<double>(glitch::os::Timer::getRealTime());
    lua_pushnumber(m_lua_State, seed);
    lua_pcall(m_lua_State, 1, 0, 0);

    m_unk_4 = new LuaThread[MAX_LUA_THREADS];
    RegisterScriptFunctions();
    RegisterEnums(m_lua_State);

    lua_createtable(m_lua_State, 0, 0);
    lua_setfield(m_lua_State, LUA_GLOBALSINDEX, "Level");
}
