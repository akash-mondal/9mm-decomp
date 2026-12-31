#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x2C
struct CPool {
    CPool(CGameObjectManager *, CContainerPool *); // 0x100cd2
    ~CPool(); // 0x100e20
    CGameObject *CreatePoolElement(); // 0x100d20
    void Update(unsigned int); // 0x100db4
    void Clear(); // 0x100f74
    void Resize(int); // 0x1010c6
    void Init(); // 0x101110
    void FreeElement(CGameObject *); // 0x101136
    void FreeElementsInArea(glitch::core::aabbox3df &); // 0x101216
    CGameObject *GetElement(bool, bool); // 0x1012b8

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    std::list<CGameObject *> m_unk_10; // +0x10
    std::list<CGameObject *> m_unk_18; // +0x18
    std::list<CGameObject *> m_unk_20; // +0x20
    CGameObjectManager *m_gameObjectManager; // +0x28
};
SIZE_IS(CPool, 0x2C);
AT(CPool, m_unk_0, 0x0);
AT(CPool, m_unk_10, 0x10);
AT(CPool, m_gameObjectManager, 0x28);
