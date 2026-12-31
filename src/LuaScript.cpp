// Gameplay/Core/Scripts/LuaScript.cpp: the script manager and its threads
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#define EVENT_MANAGER_FILE "../../src/GamePlay/Core/EventsManager/EventManager.h"
#include "game/CLuaScriptManager.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMotionComponent.h"
#include "game/GlobalEventManager.h"
#include "game/IEvent.h"
#include "game/LuaThread.h"
#include "glitch/os/Timer.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define SCRIPT_ASSERT(condition, text, line) \
    if (!(condition)) \
    printf("assert %s failed(%d) %s\n", text, line, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.cpp")

typedef int (*lua_CFunction)(lua_State *);
typedef void *(*lua_Alloc)(void *userData, void *block, size_t oldSize, size_t newSize);

extern "C" {
lua_State *lua_newstate(lua_Alloc allocator, void *userData);
void lua_close(lua_State *state);
lua_State *lua_newthread(lua_State *state);
lua_CFunction lua_atpanic(lua_State *state, lua_CFunction panic);
int lua_gettop(lua_State *state);
void lua_settop(lua_State *state, int index);
void lua_remove(lua_State *state, int index);
int lua_type(lua_State *state, int index);
const char *lua_typename(lua_State *state, int type);
double lua_tonumber(lua_State *state, int index);
int lua_tointeger(lua_State *state, int index);
int lua_toboolean(lua_State *state, int index);
const char *lua_tolstring(lua_State *state, int index, size_t *length);
void *lua_touserdata(lua_State *state, int index);
void lua_pushnumber(lua_State *state, double value);
void lua_pushinteger(lua_State *state, int value);
void lua_pushstring(lua_State *state, const char *text);
void lua_pushcclosure(lua_State *state, lua_CFunction function, int count);
void lua_pushlightuserdata(lua_State *state, void *pointer);
void lua_gettable(lua_State *state, int index);
void lua_getfield(lua_State *state, int index, const char *name);
void lua_rawgeti(lua_State *state, int index, int number);
void lua_createtable(lua_State *state, int arraySize, int recordSize);
void lua_setfield(lua_State *state, int index, const char *name);
int lua_pcall(lua_State *state, int arguments, int results, int errorFunction);
int lua_resume(lua_State *state, int arguments);
void luaL_openlibs(lua_State *state);
int luaL_ref(lua_State *state, int table);
void luaL_unref(lua_State *state, int table, int reference);
int luaL_loadstring(lua_State *state, const char *text);
int luaL_loadbuffer(lua_State *state, const char *buffer, size_t size, const char *name);
}

void RegisterScriptFunctions();
int RegisterEnums(lua_State *state);

enum { LUA_REGISTRYINDEX = -10000, LUA_GLOBALSINDEX = -10002, LUA_MULTRET = -1, LUA_OK = 0, LUA_YIELD = 1 };
enum { LUA_TNIL = 0, LUA_TBOOLEAN = 1, LUA_TNUMBER = 3, LUA_TSTRING = 4 };

enum { THREAD_COUNT = 50, MAX_ARGUMENTS = 32, MIN_DELAY = 16 };
enum EThreadStatus { STATUS_STOPPED = 0, STATUS_RUNNING = 1, STATUS_SLEEPING = 2, STATUS_WAITING_FOR_FUNCTION = 3, STATUS_WAITING_FOR_EVENT = 4 };
enum EWaitEvent {
    WAIT_MOTION_FINISHED = 4,
    WAIT_ANIMATION_EVENT = 5,
    WAIT_ALL_ENEMIES_DEAD = 0x1e,
    WAIT_DOG_FIGHT_END = 0x1f,
    WAIT_TARGETABLE_DIED = 0x20,
    WAIT_MINIGAME_END = 0x22,
    WAIT_HIGHWAY_SIGN = 0x23,
    WAIT_NOTHING = 0xffffffff
};
enum { EVENT_OBJECT_REMOVED = 0x25 };
enum { START_OK = 1, START_ALREADY_RUNNING = 2, START_NO_FREE_THREAD = 3 };

struct EvGameObject : IEvent {
    CGameObject *m_gameObject;
};

CLuaScriptManager *CLuaScriptManager::Singleton = 0;
bool CLuaScriptManager::s_isConsumingThreads = false;
int CLuaScriptManager::m_currentObjectPtr = 0;
int CLuaScriptManager::m_currentObjectType = 0;
std::vector<char> CLuaScriptManager::s_streamBuffer;

static inline const char *lua_tostring(lua_State *state, int index)
{
    return lua_tolstring(state, index, 0);
}

static inline void lua_pop(lua_State *state, int count)
{
    lua_settop(state, -count - 1);
}

void *LuaAllocator(void *, void *block, unsigned long oldSize, unsigned long newSize)
{
    if (newSize == 0) {
        free(block);
        return 0;
    }
    if (oldSize == 0)
        return malloc(newSize);
    return realloc(block, newSize);
}

int CLuaScriptManager::funcPanic(lua_State *state)
{
    lua_tostring(state, -1);
    lua_pop(state, 1);
    lua_getfield(state, LUA_GLOBALSINDEX, "ERROR");
    lua_tonumber(state, -1);
    SCRIPT_ASSERT(false, "0 && \"Scripting error! Check the console!\"", 150);
    return 0;
}

void lua_stackDump(lua_State *state)
{
    const int top = lua_gettop(state);
    printf("total in stack %d\n", top);
    for (int i = 1; i <= top; ++i) {
        printf("  ");
        const int type = lua_type(state, i);
        switch (type) {
        case LUA_TSTRING:
            printf("string: '%s'\n", lua_tostring(state, i));
            break;
        case LUA_TBOOLEAN:
            printf("boolean %s\n", lua_toboolean(state, i) ? "true" : "false");
            break;
        case LUA_TNUMBER:
            printf("number: %g\n", lua_tonumber(state, i));
            break;
        default:
            printf("%s\n", lua_typename(state, type));
            break;
        }
    }
    printf("\n");
}

CLuaScriptManager::CLuaScriptManager()
{
    SCRIPT_ASSERT(!Singleton, "0 == Singleton", 72);
    Singleton = this;

    m_lua_State = lua_newstate(LuaAllocator, 0);
    luaL_openlibs(m_lua_State);
    lua_atpanic(m_lua_State, funcPanic);

    lua_getfield(m_lua_State, LUA_GLOBALSINDEX, "math");
    lua_pushstring(m_lua_State, "randomseed");
    lua_gettable(m_lua_State, -2);
    lua_remove(m_lua_State, -2);
    lua_pushnumber(m_lua_State, glitch::os::Timer::getRealTime());
    lua_pcall(m_lua_State, 1, 0, 0);

    m_unk_4 = new LuaThread[THREAD_COUNT];
    RegisterScriptFunctions();
    RegisterEnums(m_lua_State);

    lua_createtable(m_lua_State, 0, 0);
    lua_setfield(m_lua_State, LUA_GLOBALSINDEX, "Level");
}

CLuaScriptManager::~CLuaScriptManager()
{
    StopThreads();
    if (m_unk_4) {
        delete[] m_unk_4;
        m_unk_4 = 0;
    }
    lua_close(m_lua_State);
    SCRIPT_ASSERT(Singleton, "Singleton", 105);
    Singleton = 0;
}

void CLuaScriptManager::Init()
{
    StopThreads();
    m_unk_8.clear();
    m_unk_14.clear();
    m_unk_20 = false;
}

void CLuaScriptManager::StopThreads()
{
    s_isConsumingThreads = true;
    for (int i = 0; i < THREAD_COUNT; ++i)
        m_unk_4[i].Stop();
    lua_settop(m_lua_State, 0);
    s_isConsumingThreads = false;
}

int CLuaScriptManager::GetFuncRef(const char *name)
{
    lua_getfield(m_lua_State, LUA_GLOBALSINDEX, name);
    const int reference = luaL_ref(m_lua_State, LUA_REGISTRYINDEX);
    lua_settop(m_lua_State, 0);
    return reference;
}

void CLuaScriptManager::SetGlobal(const char *name, int value)
{
    lua_pushinteger(m_lua_State, value);
    lua_setfield(m_lua_State, LUA_GLOBALSINDEX, name);
}

bool CLuaScriptManager::LoadFromString(const char *script)
{
    const bool failed = luaL_loadstring(m_lua_State, script) || lua_pcall(m_lua_State, 0, LUA_MULTRET, 0);
    lua_settop(m_lua_State, 0);
    return failed;
}

void CLuaScriptManager::RegisterCFunction(const char *name, int (*function)(lua_State *))
{
    lua_pushcclosure(m_lua_State, function, 0);
    lua_setfield(m_lua_State, LUA_GLOBALSINDEX, name);
}

int CLuaScriptManager::LoadFromBuffer(const char *buffer, int size, const char *name, bool execute)
{
    int result = luaL_loadbuffer(m_lua_State, buffer, size, name);
    if (result == 0 && execute) {
        result = lua_pcall(m_lua_State, 0, 0, 0);
        lua_settop(m_lua_State, 0);
    }
    return result;
}

int CLuaScriptManager::StartFunction(int function, int argumentCount, ScriptParam *arguments)
{
    int freeThread = -1;
    for (int i = 0; i < THREAD_COUNT; ++i) {
        if (m_unk_4[i].m_unk_8 != STATUS_STOPPED) {
            if (m_unk_4[i].m_unk_24 == function)
                return START_ALREADY_RUNNING;
        } else if (freeThread < 0) {
            freeThread = i;
        }
    }

    if (freeThread >= 0) {
        m_unk_4[freeThread].Start(m_lua_State, function, argumentCount, arguments);
        lua_settop(m_lua_State, 0);
        return START_OK;
    }

    lua_settop(m_lua_State, 0);
    SCRIPT_ASSERT(false, "0 && \"Cannot create thread!\"", 285);
    return START_NO_FREE_THREAD;
}

void CLuaScriptManager::Update(int deltaTime)
{
    for (int i = 0; i < THREAD_COUNT; ++i)
        m_unk_4[i].Update(deltaTime);
    lua_settop(m_lua_State, 0);
}

void CLuaScriptManager::SkipCinematic()
{
    if (m_unk_14.size() != 0)
        m_unk_20 = true;
}

void CLuaScriptManager::StartCinematic()
{
    if (m_unk_8.size() != 0)
        m_unk_14.push_back(m_unk_8.back());
}

bool CLuaScriptManager::ShouldSkipCinematic(LuaThread *thread)
{
    if (!m_unk_20 || m_unk_14.empty())
        return false;
    if (!thread)
        thread = m_unk_8.back();
    return std::find(m_unk_14.begin(), m_unk_14.end(), thread) != m_unk_14.end();
}

void CLuaScriptManager::EndCinematic()
{
    if (m_unk_8.size() == 0)
        return;
    std::vector<LuaThread *>::iterator thread = std::find(m_unk_14.begin(), m_unk_14.end(), m_unk_8.back());
    if (thread != m_unk_14.end()) {
        m_unk_14.erase(thread);
        if (m_unk_14.empty())
            m_unk_20 = false;
    }
}

void CLuaScriptManager::ThreadStatusChangeCallback(LuaThread *thread, int oldStatus, int newStatus)
{
    // a thread that a cinematic thread starts belongs to the cinematic too
    if (newStatus == STATUS_RUNNING && oldStatus == STATUS_STOPPED) {
        if (m_unk_8.size() != 0) {
            std::vector<LuaThread *>::iterator end = m_unk_14.end();
            if (std::vector<LuaThread *>::const_iterator(std::find(m_unk_14.begin(), end, m_unk_8.back())) != std::vector<LuaThread *>::const_iterator(end))
                m_unk_14.push_back(thread);
        }
    }
    if (oldStatus != STATUS_RUNNING) {
        if (newStatus == STATUS_RUNNING)
            m_unk_8.push_back(thread);
    }

    if (oldStatus != STATUS_STOPPED && newStatus == STATUS_STOPPED) {
        if (!m_unk_14.empty() && !m_unk_8.empty()) {
            std::vector<LuaThread *>::iterator cinematic = std::find(m_unk_14.begin(), m_unk_14.end(), m_unk_8.back());
            if (cinematic != m_unk_14.end()) {
                m_unk_14.erase(cinematic);
                if (m_unk_14.empty())
                    m_unk_20 = false;
            }
        }
    }
    if (oldStatus == STATUS_RUNNING && newStatus != STATUS_RUNNING)
        m_unk_8.pop_back();
}

int LuaThread::GetType() const
{
    return 0x30;
}

LuaThread::LuaThread()
{
    SetStatus(STATUS_STOPPED);
    m_unk_10 = 0;
    m_unk_1C = 0;
    m_lua_State = 0;
    m_unk_14 = WAIT_NOTHING;
    m_unk_34 = 0;
    GlobalEventManager::GetInstance()->attach(EVENT_OBJECT_REMOVED, this);
}

LuaThread::~LuaThread()
{
    detachEvent();
    GlobalEventManager::GetInstance()->detach(EVENT_OBJECT_REMOVED, this);
    if (m_unk_8 != STATUS_STOPPED)
        luaL_unref(m_lua_State, LUA_REGISTRYINDEX, m_unk_28);
}

void LuaThread::detachEvent()
{
    if (m_unk_14 == WAIT_NOTHING)
        return;

    if (m_gameObject) {
        switch (m_unk_14) {
        case WAIT_MOTION_FINISHED:
            if (m_gameObject->m_motionComponent)
                m_gameObject->m_motionComponent->m_componentListenerArray.RemoveComponent(this);
            break;
        case WAIT_ANIMATION_EVENT:
            if (m_gameObject->m_animationComponent)
                m_gameObject->m_animationComponent->m_unk_1D8.RemoveComponent(this);
            break;
        }
        m_gameObject = 0;
    } else {
        GlobalEventManager::GetInstance()->detach(m_unk_14, this);
    }
    m_unk_14 = WAIT_NOTHING;
}

void LuaThread::SetStatus(int status)
{
    m_unk_C = m_unk_8;
    m_unk_8 = status;
    CLuaScriptManager::GetInstance()->ThreadStatusChangeCallback(this, m_unk_C, status);
}

void LuaThread::Stop()
{
    detachEvent();
    if (m_unk_8 != STATUS_STOPPED) {
        m_unk_10 = 0;
        luaL_unref(m_lua_State, LUA_REGISTRYINDEX, m_unk_28);
        SetStatus(STATUS_STOPPED);
    }
    m_unk_C = STATUS_STOPPED;
}

void LuaThread::HandleYield()
{
    const int reason = lua_tointeger(m_unk_1C, 1);
    if (reason == STATUS_WAITING_FOR_FUNCTION) {
        m_unk_30 = lua_touserdata(m_unk_1C, 2);
        m_unk_34 = reinterpret_cast<bool (*)(void *)>(lua_touserdata(m_unk_1C, 3));
        SetStatus(STATUS_WAITING_FOR_FUNCTION);
    } else if (reason == STATUS_SLEEPING) {
        const int delay = lua_tointeger(m_unk_1C, 2);
        if (delay <= MIN_DELAY)
            m_unk_10 = 0;
        m_unk_10 += delay;
        SetStatus(STATUS_SLEEPING);
    } else if (reason == STATUS_WAITING_FOR_EVENT) {
        const char *event = lua_tostring(m_unk_1C, 2);
        SetStatus(STATUS_WAITING_FOR_EVENT);
        if (strcmp(event, "AllEnemiesDead") == 0) {
            m_unk_14 = WAIT_ALL_ENEMIES_DEAD;
            GlobalEventManager::GetInstance()->attach(WAIT_ALL_ENEMIES_DEAD, this);
        }
        if (strcmp(event, "DogFightEnd") == 0) {
            m_unk_14 = WAIT_DOG_FIGHT_END;
            GlobalEventManager::GetInstance()->attach(WAIT_DOG_FIGHT_END, this);
        } else if (strcmp(event, "TargetableDied") == 0) {
            m_unk_14 = WAIT_TARGETABLE_DIED;
            GlobalEventManager::GetInstance()->attach(WAIT_TARGETABLE_DIED, this);
        } else if (strcmp(event, "MotionFinished") == 0) {
            const int id = lua_tointeger(m_unk_1C, 3);
            CGameObject *object = CLevel::GetLevel()->FindObject(id);
            if (object && object->m_motionComponent) {
                object->m_motionComponent->m_componentListenerArray.AddComponent(this);
                m_unk_14 = WAIT_MOTION_FINISHED;
                m_gameObject = object;
            }
        } else if (strcmp(event, "MinigameEnd") == 0) {
            m_unk_14 = WAIT_MINIGAME_END;
            GlobalEventManager::GetInstance()->attach(WAIT_MINIGAME_END, this);
        } else if (strcmp(event, "HighwaySign") == 0) {
            m_unk_14 = WAIT_HIGHWAY_SIGN;
            GlobalEventManager::GetInstance()->attach(WAIT_HIGHWAY_SIGN, this);
        } else {
            const int id = lua_tointeger(m_unk_1C, 3);
            CGameObject *object = CLevel::GetLevel()->FindObject(id);
            if (object && object->m_animationComponent) {
                object->m_animationComponent->m_unk_1D8.AddComponent(this);
                m_unk_14 = WAIT_ANIMATION_EVENT;
                m_gameObject = object;
            }
        }
    }
}

void LuaThread::Resume(int argumentCount)
{
    SetStatus(STATUS_RUNNING);
    const int result = lua_resume(m_unk_1C, argumentCount);
    if (result != LUA_YIELD) {
        if (result != LUA_OK) {
            if (result > LUA_YIELD)
                lua_stackDump(m_lua_State);
        }
        SetStatus(STATUS_STOPPED);
        luaL_unref(m_lua_State, LUA_REGISTRYINDEX, m_unk_28);
    } else {
        HandleYield();
    }
}

void LuaThread::OnEvent(int event, const void *data)
{
    if (m_unk_14 != static_cast<unsigned int>(event))
        return;
    if (m_unk_14 == WAIT_ANIMATION_EVENT) {
        const char *name = lua_tostring(m_unk_1C, 2);
        if (strcmp(name, *static_cast<const char *const *>(data)) != 0)
            return;
    }

    lua_pushlightuserdata(m_lua_State, m_unk_2C);
    lua_setfield(m_lua_State, LUA_GLOBALSINDEX, "this");
    detachEvent();
    Resume(0);
    lua_settop(m_lua_State, 0);
}

void LuaThread::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 == EVENT_OBJECT_REMOVED) {
        if (m_gameObject == static_cast<const EvGameObject *>(event)->m_gameObject)
            detachEvent();
        return;
    }
    if (event->m_unk_4 != m_unk_14)
        return;

    lua_pushlightuserdata(m_lua_State, m_unk_2C);
    lua_setfield(m_lua_State, LUA_GLOBALSINDEX, "this");
    detachEvent();
    Resume(0);
    lua_settop(m_lua_State, 0);
}

bool LuaThread::Start(lua_State *state, int function, int argumentCount, ScriptParam *arguments)
{
    lua_getfield(state, LUA_GLOBALSINDEX, "this");
    m_unk_2C = lua_touserdata(state, -1);
    lua_pop(state, 1);

    m_lua_State = state;
    m_unk_10 = 0;
    m_unk_1C = lua_newthread(state);
    m_unk_28 = luaL_ref(state, LUA_REGISTRYINDEX);
    m_unk_24 = function;
    lua_rawgeti(m_unk_1C, LUA_REGISTRYINDEX, m_unk_24);
    SCRIPT_ASSERT(argumentCount < MAX_ARGUMENTS, "paramCount < k_maxArgs", 969);

    if (lua_type(m_unk_1C, -1) != LUA_TNIL) {
        for (int i = 0; i < argumentCount; ++i) {
            if (arguments[i].m_type == ScriptParam::INTEGER)
                lua_pushinteger(m_unk_1C, arguments[i].m_integer);
            else if (arguments[i].m_type == ScriptParam::FLOAT)
                lua_pushnumber(m_unk_1C, arguments[i].m_float);
        }
        Resume(argumentCount);
        return false;
    }
    lua_pop(m_unk_1C, 1);
    luaL_unref(m_lua_State, LUA_REGISTRYINDEX, m_unk_28);
    return true;
}

void LuaThread::Update(int deltaTime)
{
    switch (m_unk_8) {
    case STATUS_RUNNING:
        SCRIPT_ASSERT(false, "0 && \"I dont think this should happen ...!\"", 734);
        break;
    case STATUS_WAITING_FOR_FUNCTION:
        if (CLuaScriptManager::GetInstance()->ShouldSkipCinematic(this))
            Resume(0);
        if (m_unk_34) {
            if (m_unk_34(m_unk_30)) {
                lua_pushlightuserdata(m_lua_State, m_unk_2C);
                lua_setfield(m_lua_State, LUA_GLOBALSINDEX, "this");
                m_unk_34 = 0;
                Resume(0);
            }
            lua_settop(m_lua_State, 0);
        }
        break;
    case STATUS_SLEEPING:
        if (CLuaScriptManager::GetInstance()->ShouldSkipCinematic(this)) {
            lua_pushlightuserdata(m_lua_State, m_unk_2C);
            lua_setfield(m_lua_State, LUA_GLOBALSINDEX, "this");
            m_unk_10 = 0;
            Resume(0);
        } else {
            m_unk_10 -= deltaTime;
            if (m_unk_10 <= 0) {
                lua_pushlightuserdata(m_lua_State, m_unk_2C);
                lua_setfield(m_lua_State, LUA_GLOBALSINDEX, "this");
                Resume(0);
            }
        }
        lua_settop(m_lua_State, 0);
        break;
    case STATUS_WAITING_FOR_EVENT:
        if (CLuaScriptManager::GetInstance()->ShouldSkipCinematic(this))
            Resume(0);
        break;
    }

    if (m_unk_8 != STATUS_WAITING_FOR_EVENT)
        detachEvent();
}
