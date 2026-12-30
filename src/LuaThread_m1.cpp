#include "game/LuaThread.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMotionComponent.h"
#include "game/GlobalEventManager.h"

struct ScriptParam {
    char type;
    union {
        int intValue;
        float floatValue;
    };
};

extern "C" {
void lua_getfield(lua_State *, int, const char *);
void lua_setfield(lua_State *, int, const char *);
void lua_settop(lua_State *, int);
void *lua_touserdata(lua_State *, int);
const char *lua_tolstring(lua_State *, int, size_t *);
int lua_tointeger(lua_State *, int);
void lua_pushlightuserdata(lua_State *, void *);
void lua_pushinteger(lua_State *, int);
void lua_pushnumber(lua_State *, double);
lua_State *lua_newthread(lua_State *);
void lua_rawgeti(lua_State *, int, int);
int lua_type(lua_State *, int);
int luaL_ref(lua_State *, int);
void luaL_unref(lua_State *, int, int);
int lua_resume(lua_State *, int);
}

void lua_stackDump(lua_State *);

struct EvGameObject : IEvent {
    CGameObject *m_gameObject;
};

static const int kLuaRegistryIndex = -10000;
static const int kLuaGlobalsIndex = -10002;

static GlobalEventManager *GetGlobalEventManager()
{
    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
               "../../src/GamePlay/Core/EventsManager/EventManager.h");
    }
    return GlobalEventManager::Singleton;
}

static CLuaScriptManager *GetLuaScriptManager()
{
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    return CLuaScriptManager::Singleton;
}

bool LuaThread::Start(lua_State *mainState, int funcRef, int paramCount, ScriptParam *params)
{
    lua_getfield(mainState, kLuaGlobalsIndex, "this");
    m_unk_2C = reinterpret_cast<int>(lua_touserdata(mainState, -1));
    lua_settop(mainState, -2);

    m_lua_State = mainState;
    m_unk_10 = 0;

    lua_State *threadState = lua_newthread(mainState);
    m_unk_1C = reinterpret_cast<int>(threadState);
    m_unk_28 = luaL_ref(mainState, kLuaRegistryIndex);
    m_unk_24 = funcRef;

    lua_rawgeti(threadState, kLuaRegistryIndex, funcRef);
    if (paramCount >= 32) {
        printf("assert %s failed(%d) %s\n", "paramCount < k_maxArgs", 969,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.cpp");
    }

    if (lua_type(threadState, -1) == 0) {
        lua_settop(threadState, -2);
        luaL_unref(m_lua_State, kLuaRegistryIndex, m_unk_28);
        return true;
    }

    for (int i = 0; i < paramCount; ++i) {
        if (params[i].type == 0) {
            lua_pushinteger(threadState, params[i].intValue);
        } else if (params[i].type == 1) {
            lua_pushnumber(threadState, static_cast<double>(params[i].floatValue));
        }
    }

    Resume(paramCount);
    return false;
}

void LuaThread::Update(int dt)
{
    switch (m_unk_8) {
    case 1:
        printf("assert %s failed(%d) %s\n",
               "0 && \"I dont think this should happen ...!\"", 734,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.cpp");
        break;
    case 2:
        if (GetLuaScriptManager()->ShouldSkipCinematic(this)) {
            lua_pushlightuserdata(m_lua_State, reinterpret_cast<void *>(m_unk_2C));
            lua_setfield(m_lua_State, kLuaGlobalsIndex, "this");
            m_unk_10 = 0;
            Resume(0);
        } else {
            m_unk_10 -= dt;
            if (m_unk_10 <= 0) {
                lua_pushlightuserdata(m_lua_State, reinterpret_cast<void *>(m_unk_2C));
                lua_setfield(m_lua_State, kLuaGlobalsIndex, "this");
                Resume(0);
            }
        }
        lua_settop(m_lua_State, 0);
        break;
    case 3:
        if (GetLuaScriptManager()->ShouldSkipCinematic(this)) {
            Resume(0);
        }
        if (m_unk_34) {
            typedef bool (*WaitFunc)(int);
            WaitFunc waitFunc = reinterpret_cast<WaitFunc>(m_unk_34);
            if (waitFunc(m_unk_30)) {
                lua_pushlightuserdata(m_lua_State, reinterpret_cast<void *>(m_unk_2C));
                lua_setfield(m_lua_State, kLuaGlobalsIndex, "this");
                m_unk_34 = 0;
                Resume(0);
            }
            lua_settop(m_lua_State, 0);
        }
        break;
    case 4:
        if (GetLuaScriptManager()->ShouldSkipCinematic(this)) {
            Resume(0);
        }
        break;
    default:
        break;
    }

    if (m_unk_8 != 4) {
        detachEvent();
    }
}

void LuaThread::GetType() const
{
}
