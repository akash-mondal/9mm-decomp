#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x24
struct CLuaScriptManager {
    ~CLuaScriptManager(); // 0x101dde
    CLuaScriptManager(); // 0x102a3a
    static bool funcPanic(lua_State *); // 0x10151a
    int GetFuncRef(const char *); // 0x101692
    void SetGlobal(const char *, int); // 0x1016ea
    bool LoadFromString(const char *); // 0x101728
    void RegisterCFunction(const char *, int (*)(lua_State *)); // 0x101794
    int LoadFromBuffer(const char *, int, const char *, bool); // 0x1017da
    void SkipCinematic(); // 0x101896
    void StartCinematic(); // 0x1018b0
    bool ShouldSkipCinematic(LuaThread *); // 0x101aea
    void EndCinematic(); // 0x101b44
    void ThreadStatusChangeCallback(LuaThread *, int, int); // 0x101ba0
    void StopThreads(); // 0x101d5c
    void Init(); // 0x101db6
    int StartFunction(int, int, ScriptParam *); // 0x10260e
    void Update(int); // 0x10291e

    static unsigned char s_streamBuffer[12]; // 0x58dd0c
    static int m_currentObjectPtr; // 0x518c40
    static int m_currentObjectType; // 0x518c44
    static bool s_isConsumingThreads; // 0x518c3c
    static CLuaScriptManager *Singleton; // 0x518c38
    static CLuaScriptManager *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 163, SOURCE_ROOT "../../src/Gameplay/Core/Scripts/LuaScript.h");
        return Singleton;
    }

    lua_State *m_lua_State; // +0x0
    LuaThread *m_unk_4; // +0x4
    std::vector<LuaThread *> m_unk_8; // +0x8
    std::vector<LuaThread *> m_unk_14; // +0x14
    bool m_unk_20; // +0x20
};
SIZE_IS(CLuaScriptManager, 0x24);
AT(CLuaScriptManager, m_lua_State, 0x0);
AT(CLuaScriptManager, m_unk_8, 0x8);
AT(CLuaScriptManager, m_unk_20, 0x20);
