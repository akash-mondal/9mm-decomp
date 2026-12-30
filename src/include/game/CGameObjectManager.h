#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4C
struct CGameObjectManager {
    struct TObjectData;
    // size not seen
    struct TObjectData {
        bool m_unk_0;
        IComponentBase *m_unk_4;
    };
    virtual ~CGameObjectManager(); // slot +0x00 0xefcc0

    CGameObjectManager(); // 0xf0300
    CComponentLevelPool *GetComponentTemplateFromObject(int, int); // 0xefa2c
    void Unload(); // 0xefaf0
    void Load(); // 0xefd7e
    CGameCamera *CreateObject(int, CMemoryStream *, CZone *); // 0xf03d2
    CGameObject *CreateObjectFromLibrary(int, CZone *, const char *); // 0xf06f8

    std::map<int, std::map<int, CGameObjectManager::TObjectData> > m_unk_4; // +0x4
    std::map<int, std::vector<int> > m_unk_1C; // +0x1C
    std::map<glitch::core::stringc, int> m_unk_34; // +0x34
};
SIZE_IS(CGameObjectManager, 0x4C);
AT(CGameObjectManager, m_unk_4, 0x4);
AT(CGameObjectManager, m_unk_34, 0x34);
