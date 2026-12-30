#include "game/CLuaScriptManager.h"
#include "game/LuaThread.h"
#include <algorithm>
#include "functions.h"
#include "globals.h"

extern "C" {
const char *lua_tolstring(lua_State *, int, size_t *);
void lua_settop(lua_State *, int);
void lua_getfield(lua_State *, int, const char *);
double lua_tonumber(lua_State *, int);
int luaL_ref(lua_State *, int);
void lua_pushinteger(lua_State *, int);
void lua_setfield(lua_State *, int, const char *);
int luaL_loadstring(lua_State *, const char *);
int lua_pcall(lua_State *, int, int, int);
void lua_pushcclosure(lua_State *, int (*)(lua_State *), int);
int luaL_loadbuffer(lua_State *, const char *, size_t, const char *);
void lua_close(lua_State *);
}

struct IteratorCategory {
    unsigned char value;
};

struct LuaThreadVirtualView {
    virtual void Destroy();
};

struct ThreadArrayHeader {
    int count;
};

extern "C" std::vector<LuaThread *>::iterator fn_00444e2a(
    std::vector<LuaThread *>::iterator, std::vector<LuaThread *>::iterator,
    LuaThread **, IteratorCategory);
extern "C" void fn_004444d6(std::vector<LuaThread *> *, std::vector<LuaThread *>::iterator);
extern "C" void fn_00102ede(std::vector<LuaThread *> *, LuaThread **);

namespace {

const int kThreadCount = 50;
const int kLuaRegistryIndex = -10000;
const int kLuaGlobalsIndex = -10002;
const int kLuaMultiRet = -1;
const char *const kLuaScriptPath =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.cpp";

bool HasThreads(const std::vector<LuaThread *> &threads)
{
    volatile std::vector<LuaThread *>::difference_type count = threads.end() - threads.begin();
    return count != 0;
}

}

bool CLuaScriptManager::funcPanic(lua_State *luaState)
{
    lua_tolstring(luaState, -1, 0);
    lua_settop(luaState, -2);
    lua_getfield(luaState, kLuaGlobalsIndex, "ERROR");
    lua_tonumber(luaState, -1);
    printf("assert %s failed(%d) %s\n",
           "0 && \"Scripting error! Check the console!\"", 150, kLuaScriptPath);
    return false;
}

int CLuaScriptManager::GetFuncRef(const char *functionName)
{
    lua_getfield(m_lua_State, kLuaGlobalsIndex, functionName);
    int functionRef = luaL_ref(m_lua_State, kLuaRegistryIndex);
    lua_settop(m_lua_State, 0);
    return functionRef;
}

void CLuaScriptManager::SetGlobal(const char *name, int value)
{
    lua_pushinteger(m_lua_State, value);
    lua_setfield(m_lua_State, kLuaGlobalsIndex, name);
}

bool CLuaScriptManager::LoadFromString(const char *script)
{
    bool failed = false;
    if (luaL_loadstring(m_lua_State, script) != 0) {
        failed = true;
    } else if (lua_pcall(m_lua_State, 0, kLuaMultiRet, 0) != 0) {
        failed = true;
    }
    lua_settop(m_lua_State, 0);
    return failed;
}

void CLuaScriptManager::RegisterCFunction(const char *name, int (*function)(lua_State *))
{
    lua_pushcclosure(m_lua_State, function, 0);
    lua_setfield(m_lua_State, kLuaGlobalsIndex, name);
}

int CLuaScriptManager::LoadFromBuffer(const char *buffer, int bufferSize, const char *name, bool execute)
{
    int result = luaL_loadbuffer(m_lua_State, buffer, bufferSize, name);
    if (result == 0 && execute) {
        result = lua_pcall(m_lua_State, 0, 0, 0);
        lua_settop(m_lua_State, 0);
    }
    return result;
}

bool CLuaScriptManager::ShouldSkipCinematic(LuaThread *thread)
{
    if (!m_unk_20 || m_unk_14.empty())
        return false;

    LuaThread *requestedThread = thread;
    if (thread == 0)
        thread = m_unk_8.back();

    std::vector<LuaThread *>::iterator last = m_unk_14.end();
    IteratorCategory category = {static_cast<unsigned char>(
        reinterpret_cast<unsigned int>(requestedThread == 0 ? thread : reinterpret_cast<LuaThread *>(this)))};
    std::vector<LuaThread *>::iterator it =
        fn_00444e2a(m_unk_14.begin(), last, &thread, category);
    return it != last;
}

void CLuaScriptManager::EndCinematic()
{
    if (HasThreads(m_unk_8)) {
        LuaThread **target = &m_unk_8.back();
        IteratorCategory category = {static_cast<unsigned char>(reinterpret_cast<unsigned int>(target))};
        std::vector<LuaThread *>::iterator it =
            fn_00444e2a(m_unk_14.begin(), m_unk_14.end(), target, category);
        if (it != m_unk_14.end()) {
            fn_004444d6(&m_unk_14, it);
            if (HasThreads(m_unk_14) == false)
                m_unk_20 = false;
        }
    }
}

void CLuaScriptManager::ThreadStatusChangeCallback(LuaThread *thread, int oldStatus, int newStatus)
{
    if (oldStatus != 1 && newStatus == 1) {
        if (oldStatus == 0 && HasThreads(m_unk_8)) {
            std::vector<LuaThread *>::iterator last = m_unk_14.end();
            LuaThread **target = &m_unk_8.back();
            IteratorCategory category = {static_cast<unsigned char>(reinterpret_cast<unsigned int>(target))};
            if (fn_00444e2a(m_unk_14.begin(), last, target, category) != last)
                fn_00102ede(&m_unk_14, &thread);
        }
        fn_00102ede(&m_unk_8, &thread);
    }

    if (oldStatus != 0 && newStatus == 0 && HasThreads(m_unk_14) && HasThreads(m_unk_8)) {
        IteratorCategory category = {0};
        std::vector<LuaThread *>::iterator it =
            fn_00444e2a(m_unk_14.begin(), m_unk_14.end(), &m_unk_8.back(), category);
        if (it != m_unk_14.end()) {
            fn_004444d6(&m_unk_14, it);
            if (HasThreads(m_unk_14) == false)
                m_unk_20 = false;
        }
    }

    if (oldStatus == 1 && newStatus != 1)
        m_unk_8.pop_back();
}

void CLuaScriptManager::StopThreads()
{
    s_isConsumingThreads = true;
    for (int i = 0; i < kThreadCount; ++i)
        m_unk_4[i].Stop();
    lua_settop(m_lua_State, 0);
    s_isConsumingThreads = false;
}

void CLuaScriptManager::Init()
{
    StopThreads();
    m_unk_8.clear();
    m_unk_14.clear();
    m_unk_20 = false;
}

CLuaScriptManager::~CLuaScriptManager()
{
    StopThreads();
    if (m_unk_4 != 0) {
        ThreadArrayHeader *header = reinterpret_cast<ThreadArrayHeader *>(m_unk_4) - 1;
        LuaThread *thread = m_unk_4 + header->count;
        while (thread != m_unk_4) {
            --thread;
            reinterpret_cast<LuaThreadVirtualView *>(thread)->Destroy();
        }
        ::operator delete[](header);
        m_unk_4 = 0;
    }
    lua_close(m_lua_State);
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 105, kLuaScriptPath);
    Singleton = 0;
}

void CLuaScriptManager::SkipCinematic()
{
    if ((reinterpret_cast<int>(&*m_unk_14.end()) - reinterpret_cast<int>(&*m_unk_14.begin())) >> 2) {
        m_unk_20 = 1;
    }
}

void CLuaScriptManager::StartCinematic()
{
    LuaThread **luaThread = &*m_unk_8.end();
    if ((reinterpret_cast<int>(luaThread) - reinterpret_cast<int>(&*m_unk_8.begin())) >> 2) {
        m_unk_14.push_back(luaThread[-1]);
    }
}
