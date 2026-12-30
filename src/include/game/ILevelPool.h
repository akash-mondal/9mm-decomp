#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x30 (never allocated alone)
struct ILevelPool {
    virtual ~ILevelPool(); // slot +0x00 0x2da4c

    ILevelPool(); // 0x2d7b6
    CGameObject *GetElementByIndex(int, bool, bool); // 0x2d7fe
    void Destroy(); // 0x2d828
    void InitPools(); // 0x2d87c
    void Reset(); // 0x2d8b2
    CGameObject *GetElementById(int, bool, bool); // 0x2d8e8
    void Update(int); // 0x2d946
    void FreeEffectsInArea(glitch::core::aabbox3df &); // 0x2d984
    int GetPoolIndexForEffect(const char *); // 0x2d9c6
    void Load(CTemplateLevelPool *); // 0x2db0e
    void Load(CComponentLevelPool *); // 0x2db18
    template<typename M0> void LoadInternal(M0 *); // 0x2e254

    CGameObjectManager *m_gameObjectManager; // +0x4
    char pad_8[4]; // +0x8
    std::vector<CPool *> m_unk_C; // +0xC
    std::map<glitch::core::stringc, int> m_unk_18; // +0x18
};
SIZE_IS(ILevelPool, 0x30); // estimated
AT(ILevelPool, m_gameObjectManager, 0x4);
AT(ILevelPool, m_unk_18, 0x18);
