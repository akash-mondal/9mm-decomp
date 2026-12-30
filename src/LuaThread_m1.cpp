#include "game/LuaThread.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMotionComponent.h"
#include "game/GlobalEventManager.h"
#include "game/IEvent.h"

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

extern char g_00522be8;
extern char g_00522c04;

struct EvGameObject : IEvent {
    CGameObject *m_gameObject;
};

struct LuaThreadVTableSlots {
    void *eventRecv;
    void *componentEventListener;
};

static void SetLuaThreadVtables(LuaThread *thread)
{
    LuaThreadVTableSlots *slots = reinterpret_cast<LuaThreadVTableSlots *>(thread);
    slots->eventRecv = &g_00522be8;
    slots->componentEventListener = &g_00522c04;
}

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

int LuaThread::GetType() const
{
    return 0x30;
}

LuaThread::LuaThread()
{
    SetLuaThreadVtables(this);
    SetStatus(0);
    m_unk_10 = 0;
    m_unk_1C = 0;
    m_lua_State = NULL;
    m_unk_14 = 0xffffffffu;
    m_unk_34 = 0;
    GetGlobalEventManager()->attach(0x25, this);
}

LuaThread::~LuaThread()
{
    SetLuaThreadVtables(this);
    detachEvent();
    GetGlobalEventManager()->detach(0x25, this);
    if (m_unk_8) {
        luaL_unref(m_lua_State, kLuaRegistryIndex, m_unk_28);
    }
}

void LuaThread::detachEvent()
{
    if (m_unk_14 == 0xffffffffu) {
        return;
    }

    if (m_gameObject) {
        if (m_unk_14 == 4) {
            if (m_gameObject->m_motionComponent) {
                m_gameObject->m_motionComponent->m_componentListenerArray.RemoveComponent(this);
            }
        } else if (m_unk_14 == 5) {
            if (m_gameObject->m_animationComponent) {
                m_gameObject->m_animationComponent->m_unk_1D8.RemoveComponent(this);
            }
        }
        m_gameObject = NULL;
    } else {
        GetGlobalEventManager()->detach(m_unk_14, this);
    }

    m_unk_14 = 0xffffffffu;
}

void LuaThread::SetStatus(int status)
{
    int previousStatus = m_unk_8;
    m_unk_C = previousStatus;
    m_unk_8 = status;
    GetLuaScriptManager()->ThreadStatusChangeCallback(this, previousStatus, status);
}

void LuaThread::Stop()
{
    detachEvent();
    if (m_unk_8) {
        m_unk_10 = 0;
        luaL_unref(m_lua_State, kLuaRegistryIndex, m_unk_28);
        SetStatus(0);
    }
    m_unk_C = 0;
}

void LuaThread::Resume(int argumentCount)
{
    SetStatus(1);
    int result = lua_resume(reinterpret_cast<lua_State *>(m_unk_1C), argumentCount);
    if (result != 1) {
        if (result != 0) {
            if (result > 1) {
                lua_stackDump(m_lua_State);
            }
        }
        SetStatus(0);
        luaL_unref(m_lua_State, kLuaRegistryIndex, m_unk_28);
    } else {
        HandleYield();
    }
}

void LuaThread::OnEvent(int eventId, const void *data)
{
    if (m_unk_14 != static_cast<unsigned int>(eventId)) {
        return;
    }

    if (m_unk_14 == 5) {
        const char *name = lua_tolstring(reinterpret_cast<lua_State *>(m_unk_1C), 2, NULL);
        const char *expectedName = *reinterpret_cast<const char *const *>(data);
        if (strcmp(name, expectedName) != 0) {
            return;
        }
    }

    lua_pushlightuserdata(m_lua_State, reinterpret_cast<void *>(m_unk_2C));
    lua_setfield(m_lua_State, kLuaGlobalsIndex, "this");
    detachEvent();
    Resume(0);
    lua_settop(m_lua_State, 0);
}

void LuaThread::onEvent(const IEvent *event, const EventManager *manager)
{
    if (event->m_unk_4 == 0x25) {
        const EvGameObject *gameObjectEvent = static_cast<const EvGameObject *>(event);
        if (m_gameObject == gameObjectEvent->m_gameObject) {
            detachEvent();
        }
        return;
    }

    if (event->m_unk_4 != m_unk_14) {
        return;
    }

    lua_pushlightuserdata(m_lua_State, reinterpret_cast<void *>(m_unk_2C));
    lua_setfield(m_lua_State, kLuaGlobalsIndex, "this");
    detachEvent();
    Resume(0);
    lua_settop(m_lua_State, 0);
}
