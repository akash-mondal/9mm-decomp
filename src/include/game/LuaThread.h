#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentEventListener.h"
#include "game/IEventRecv.h"

// size about 0x38 (never allocated alone)
struct LuaThread : IEventRecv, IComponentEventListener {
    virtual ~LuaThread(); // slot +0x00 0x1019a2
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x08 0x10241a
    virtual void OnEvent(int, const void *); // slot +0x0C 0x102364
    virtual int GetType() const; // slot +0x10 0x101500

    LuaThread(); // 0x102976
    void detachEvent(); // 0x1018dc
    void SetStatus(int); // 0x101c94
    void Stop(); // 0x101d04
    void HandleYield(); // 0x101eaa
    void Resume(int); // 0x1022d6
    bool Start(lua_State *, int, int, ScriptParam *); // 0x1024a8
    bool Update(int); // 0x1026d2

    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    unsigned int m_unk_14; // +0x14
    CGameObject *m_gameObject; // +0x18
    int m_unk_1C; // +0x1C
    lua_State *m_lua_State; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
};
SIZE_IS(LuaThread, 0x38); // estimated
AT(LuaThread, m_unk_8, 0x8);
AT(LuaThread, m_lua_State, 0x20);
AT(LuaThread, m_unk_34, 0x34);
