#include "game/CLuaScriptManager.h"
#include "game/LuaThread.h"

extern "C" void lua_settop(lua_State *, int);

namespace {

const int kThreadCount = 50;

}

CLuaScriptManager::~CLuaScriptManager()
{
    StopThreads();
}

CLuaScriptManager::CLuaScriptManager()
{
}

int CLuaScriptManager::StartFunction(int functionRef, int argument, ScriptParam *scriptParam)
{
    int freeThread = -1;

    for (int i = 0; i < kThreadCount; ++i) {
        LuaThread &thread = m_unk_4[i];
        if (thread.m_unk_8 != 0) {
            if (thread.m_unk_24 == functionRef)
                return 2;
        } else if (freeThread < 0) {
            freeThread = i;
        }
    }

    if (freeThread >= 0) {
        m_unk_4[freeThread].Start(m_lua_State, functionRef, argument, scriptParam);
        lua_settop(m_lua_State, 0);
        return 1;
    }

    lua_settop(m_lua_State, 0);
    printf("assert %s failed(%d) %s\n",
           "0 && \"Cannot create thread!\"",
           285,
           "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.cpp");
    return 3;
}

void CLuaScriptManager::Update(int deltaTime)
{
    for (int i = 0; i < kThreadCount; ++i)
        m_unk_4[i].Update(deltaTime);

    lua_settop(m_lua_State, 0);
}
